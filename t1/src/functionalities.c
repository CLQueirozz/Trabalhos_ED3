//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796


#include "functionalities.h"


// CREATE TABLE
int func1(){

    // Separa o comando em arquivoEntrada.csv arquivoSaida.bin
    char* token;
    
    token = strtok(NULL, " ");  // Nome do arquivo csv
    char *filename_csv = malloc((strlen(token)+1)*sizeof(char));
    if (filename_csv == NULL) 
        return something_went_wrong(MEMORY_ERROR, "func1", 10);

    strcpy(filename_csv, token);
    FILE* fptr_csv = fopen(filename_csv, "r");
    free(filename_csv);

    if (fptr_csv == NULL)
        return something_went_wrong(FILE_ERROR, "func1", 20);

    token = strtok(NULL, "\n");  // Nome do arquivo bin
    char *filename_bin = malloc((strlen(token)+1)*sizeof(char));
    if (filename_bin == NULL) 
        return something_went_wrong(MEMORY_ERROR, "func1", 30);

    strcpy(filename_bin, token);
    FILE* fptr_bin = fopen(filename_bin, "wb");

    if (fptr_bin == NULL){
        free(filename_bin);
        return something_went_wrong(FILE_ERROR, "func1", 40);
    }

    // Já escreve o Header no arquivo binário e marca como inconsistente
    Header header = create_header('0');
    if (write_header(&header, fptr_bin) >= ERROR){
        free(filename_bin);
        return something_went_wrong(ERROR, "func1", 50);
    }

    // Lê o csv
    char buffer[80];
    char* ptr;
    int write_result;
    Reg reg = create_reg();
    fgets(buffer, 78, fptr_csv);    // Linha de cabeçalho do csv

    while (fgets(buffer, 78, fptr_csv) != NULL){
        ptr = buffer;

        token = strsep(&ptr, ",");
        if (token != NULL)  {
            if (*token == '\0') reg.idPoPs = NULL_INT;
            else reg.idPoPs = atoi(token);
        }else {free(filename_bin); return something_went_wrong(ERROR, "func1", 60);}

        token = strsep(&ptr, ",");
        if (token != NULL)  {
            if (*token == '\0') reg.idPopsConn = NULL_INT;
            else reg.idPopsConn = atoi(token);
        }else {free(filename_bin); return something_went_wrong(ERROR, "func1", 70);}

        token = strsep(&ptr, ",");
        if (token != NULL)  {
            if (*token == '\0') reg.speed = NULL_INT;
            else reg.speed = atoi(token);
        }else {free(filename_bin); return something_went_wrong(ERROR, "func1", 80);}

        token = strsep(&ptr, "\n");
        if (token != NULL)  {
            if (*token == '\0') reg.unit = NULL_CHAR;
            else reg.unit = token[0];
        }else {free(filename_bin); return something_went_wrong(ERROR, "func1", 90);}

        write_result = write_reg(&reg, fptr_bin);  // Escreve o registro em disco
        if (write_result >= ERROR) {
            free(filename_bin);
            return something_went_wrong(ERROR, "func1", 100);
        }
        
        header.next++;  // Atualiza o proximo RRN disponivel
    }

    header.status = '1';
    header.pair_count = header.next;
    write_header(&header, fptr_bin);    // Atualiza o cabecalho

    fclose(fptr_csv);
    fclose(fptr_bin);

    BinarioNaTela(filename_bin);
    free(filename_bin);

    return OK;  // Retorna OK
}


// SELECT * FROM table
int func2(){

    // Lê o nome do arquivo arquivoEntrada.bin do comando
    char* token = strtok(NULL, " ");  // Nome do arquivo

    char *filename_bin = malloc((strlen(token))*sizeof(char));
    strcpy(filename_bin, token);
    filename_bin[strcspn(filename_bin, "\n")] = '\0'; // Tira o \n do fgets

    // Abre o arquivo e lê o header
    FILE* fptr = fopen(filename_bin, "rb");
    free(filename_bin);

    if (fptr == NULL) 
        return something_went_wrong(FILE_ERROR, "func2", 1);

    Header header;
    if (read_header(&header, fptr) >= ERROR) 
        return something_went_wrong(ERROR, "func2", 2);

    if (header.status == '0') 
        return something_went_wrong(INCONSISTENT_ERROR, "func2", 3);

    // Percorre o arquivo e lê os registros
    Reg reg;
    int found_record = 0;
    int reg_result;

    for (int j = 0; j < header.next; j++){  // Itera sobre os registros do arquivo
        reg_result = read_reg(&reg, 1, fptr);

        if (reg_result >= ERROR)
            return something_went_wrong(ERROR, "func2", 4);
        
        if (reg_result == OK_EMPTY) continue; // Ignora registros deletados

        print_reg(&reg);
        found_record = 1;
    }

    if (found_record == 0) printf("%s", NO_RECORDS);    
    fclose(fptr);

    return OK;  // Retorna OK
}


// SELECT * FROM table WHERE ...
int func3(){

    // Separa o comando em arquivoEntrada.bin e n
    char* token = strtok(NULL, " ");  // Nome do arquivo
    char *filename_bin = malloc((strlen(token)+2)*sizeof(char));
    strcpy(filename_bin, token);

    token = strtok(NULL, " ");  // Quantos selects são
    int n_selects = atoi(token);

    // Abre o arquivo e lê o header
    FILE* fptr = fopen(filename_bin, "rb");
    free(filename_bin);

    if (fptr == NULL) 
        return something_went_wrong(FILE_ERROR, "func3", 10);

    Header header;
    if (read_header(&header, fptr) >= ERROR) 
        return something_went_wrong(ERROR, "func3", 20);

    if (header.status == '0') 
        return something_went_wrong(INCONSISTENT_ERROR, "func3", 30);

    // Percorre as n buscas e guarda os filtros
    char buffer[200];
    int i = 0;
    Filter* filters = malloc(n_selects*sizeof(Filter));

    if (filters == NULL) 
        return something_went_wrong(MEMORY_ERROR, "func3", 40);

    int filter_result;

    while((i < n_selects) && (fgets(buffer, 198, stdin) != NULL)){
        if (DEBUG >= SHOW_FEW) printf("\nComando[%d]: %s", i+1, buffer);

        filter_result = build_filter(&(filters[i]), buffer);
        if(filter_result >= ERROR){
            fclose(fptr);
            free_filters(filters, n_selects);
            return something_went_wrong(ERROR, "func3", 50);
        }

        if (DEBUG >= SHOW_FEW){
            printf("Filtro[%d]: ", i+1);
            print_filter(&(filters[i]));
            printf("\n\n");
        }   
        i++;
    }

    // Para cada uma das buscas, percorre o arquivo
    Reg reg;
    int found_reg;
    int reg_result;
    int match_result;

    for (int i = 0; i < n_selects; i++){    // Itera sobre cada busca
        fseek(fptr, HEADER_SIZE, SEEK_SET);
        found_reg = 0;

        for (int j = 0; j < header.next; j++){  // Itera sobre os registros do arquivo
            reg_result = read_reg(&reg, 1, fptr);

            if (reg_result >= ERROR){
                fclose(fptr);
                free_filters(filters, n_selects);
                return something_went_wrong(ERROR, "func3", 60);
            }

            if (reg_result == OK_EMPTY) continue; // Ignora registros deletados

            match_result = reg_matches_filter(&(filters[i]), &reg);
            if (match_result == MATCH){
                if (DEBUG >= SHOW_ALL) {
                    printf("[MATCH] Filtro: "); 
                    print_filter(&(filters[i])); 
                    printf(" Reg: ");
                }

                print_reg(&reg);
                found_reg = 1;
            }
        }

        if (found_reg == 0) printf("%s", NO_RECORDS);
        printf("\n");    
    }
    
    fclose(fptr);
    free_filters(filters, n_selects);

    // Retorna OK
    return OK;
}


// SELECT * FROM table WHERE RRN = ...
int func4(){

     // Separa o comando em arquivoEntrada.bin e RRN
    char* token = strtok(NULL, " ");  // Nome do arquivo
    char *filename_bin = malloc((strlen(token)+2)*sizeof(char));
    strcpy(filename_bin, token);

    token = strtok(NULL, "\n");  // qual o RRN do registro que deseja buscar
    int RRN = atoi(token);

    // Abre o arquivo e lê o header
    FILE* fptr = fopen(filename_bin, "rb");
    free(filename_bin);

    if (fptr == NULL) 
        return something_went_wrong(FILE_ERROR, "func4", 10);

    Header header;
    if (read_header(&header, fptr) >= ERROR) 
        return something_went_wrong(ERROR, "func4", 20);

    if (header.status == '0') 
        return something_went_wrong(INCONSISTENT_ERROR, "func4", 30);

    if (RRN>= header.next)
    {
        printf("%s", NO_RECORDS);
        return OK_EMPTY;
    } // RRN inexistente

    Reg reg;
    int found_record = 0;
    int reg_result;

    int jump = HEADER_SIZE + RRN*REG_SIZE;
    fseek(fptr, jump, SEEK_SET);  // Pula para o RRN desejado
    reg_result = read_reg(&reg, 1, fptr);

    if (reg_result >= ERROR)
        return something_went_wrong(ERROR, "func4", 4);
        
    if (reg_result == OK_EMPTY) 
        return something_went_wrong(ERROR, "func4", 4); // Ignora registros deletados

    if (reg_result == OK)
    {
        print_reg(&reg);
        found_record = 1;

    }
    
    if (found_record == 0) printf("%s", NO_RECORDS);    
    fclose(fptr);

    // Retorna OK
    return OK;
}


// DELETE FROM table WHERE ...
int func5(){

    // Separa o comando em arquivoEntrada.bin e n
    char* token = strtok(NULL, " ");  // Nome do arquivo
    char *filename_bin = malloc((strlen(token)+2)*sizeof(char));
    strcpy(filename_bin, token);

    token = strtok(NULL, " ");  // Quantos deletes são
    int n_deletes = atoi(token);

    // Abre o arquivo e lê o header
    FILE* fptr = fopen(filename_bin, "rb+");
    
    if (fptr == NULL) 
        return something_went_wrong(FILE_ERROR, "func5", 10);

    Header header;
    if (read_header(&header, fptr) >= ERROR) 
        return something_went_wrong(ERROR, "func5", 20);

    if (header.status == '0') 
        return something_went_wrong(INCONSISTENT_ERROR, "func5", 30);

    switch_status(&header, fptr);

    // Percorre as n buscas e guarda os filtros
    char buffer[200];
    int i = 0;
    Filter* filters = malloc(n_deletes*sizeof(Filter));

    if (filters == NULL) 
        return something_went_wrong(MEMORY_ERROR, "func5", 40);

    int filter_result;

    while((i < n_deletes) && (fgets(buffer, 198, stdin) != NULL)){
        if (DEBUG >= SHOW_FEW) printf("\nComando[%d]: %s", i+1, buffer);
        filter_result = build_filter(&(filters[i]), buffer);
        
        if(filter_result >= ERROR){
            fclose(fptr);
            free_filters(filters, n_deletes);
            return something_went_wrong(ERROR, "func5", 50);
        }

        if (DEBUG >= SHOW_FEW){
            printf("Filtro[%d]: ", i+1);
            print_filter(&(filters[i]));
            printf("\n\n");
        }   
        i++;
    }

    // Para cada uma das buscas, percorre o arquivo
    Reg reg;
    int reg_result;
    int match_result;

    for (int i = 0; i < n_deletes; i++){    // Itera sobre cada busca
        fseek(fptr, HEADER_SIZE, SEEK_SET);

        for (int j = 0; j < header.next; j++){  // Itera sobre os registros do arquivo
            reg_result = read_reg(&reg, 1, fptr);

            if (reg_result >= ERROR){
                fclose(fptr);
                free_filters(filters, n_deletes);
                return something_went_wrong(ERROR, "func5", 60);
            }

            if (reg_result == OK_EMPTY) continue; // Ignora registros deletados
            match_result = reg_matches_filter(&(filters[i]), &reg);

            if (match_result == MATCH){
                if (DEBUG >= SHOW_ALL) {
                    printf("[MATCH] Filtro: "); 
                    print_filter(&(filters[i])); 
                    printf(" Reg: ");
                }

                int resultado = empilhar(fptr, j, &header);
            }
        }

    }
    header.status = '1';
    write_header(&header, fptr);
    fclose(fptr);
    BinarioNaTela(filename_bin);
    free(filename_bin);
    free_filters(filters, n_deletes);
   
    // Retorna OK
    return OK;
}

// INSERT INTO table (...)
int func6(){

    // Separa o comando em arquivoEntrada.bin e n
    char* token = strtok(NULL, " ");  // Nome do arquivo
    char *filename_bin = malloc((strlen(token)+2)*sizeof(char));
    strcpy(filename_bin, token);

    token = strtok(NULL, " ");  // Quantos inserts são
    int n_inserts = atoi(token);

    // Abre o arquivo e lê o header
    FILE* fptr = fopen(filename_bin, "rb+");
    if (fptr == NULL) 
        return something_went_wrong(FILE_ERROR, "func6", 10);

    Header header;
    if (read_header(&header, fptr) >= ERROR) 
        return something_went_wrong(ERROR, "func6", 20);

    if (header.status == '0') 
        return something_went_wrong(INCONSISTENT_ERROR, "func6", 30);

    switch_status(&header, fptr);

    // Percorre os n registros inseridos
    char buffer[200];
    int i = 0;

    while((i < n_inserts) && (fgets(buffer, 198, stdin) != NULL)){

        if (DEBUG >= SHOW_FEW) printf("\nComando[%d]: %s", i+1, buffer);

        Reg reg;
        reg = build_reg(buffer, header);
        int free_rrn = header.stack; // Pega o RRN livre da pilha

        if(free_rrn != -1){  
            int desemp_result = desempilhar(fptr, free_rrn, &header);
            
            if(desemp_result >= ERROR){
                fclose(fptr);
                return something_went_wrong(ERROR, "func6", 50);
            }
            fseek(fptr, HEADER_SIZE + free_rrn * REG_SIZE, SEEK_SET); // usa o valor salvo

            int write_reg_result = write_reg(&reg, fptr);

            if (write_reg_result >= ERROR){
                fclose(fptr);
                return something_went_wrong(ERROR, "func6", 55);
                }
            if (DEBUG >= SHOW_FEW){
                printf("Registro[%d]: ", i+1);
                print_reg(&reg);
                printf("\n\n");
            }   
        }
        else
        {
            fseek(fptr, 0, SEEK_END);
            int write_reg_result = write_reg(&reg, fptr);

            if (write_reg_result >= ERROR)
            {
                fclose(fptr);
                return something_went_wrong(ERROR, "func6", 65);
            }

            if (DEBUG >= SHOW_FEW){
                printf("Registro[%d]: ", i+1);
                print_reg(&reg);
                printf("\n\n");
            }   
                
            header.next++;
        }
        i++;
        }
    
    header.status = '1';
    write_header(&header, fptr);    // Atualiza o cabecalho
    fclose(fptr);
    BinarioNaTela(filename_bin);
    free(filename_bin);
    // Retorna OK
    return OK;
}


// UPDATE table SET (...) WHERE (...)
int func7(){
    // Separa o comando em arquivoEntrada.bin e n
    char* token = strtok(NULL, " ");  // Nome do arquivo
    char *filename_bin = malloc((strlen(token)+2)*sizeof(char));
    strcpy(filename_bin, token);

    token = strtok(NULL, " ");  // Quantos updates são
    int n_updates = atoi(token);

    // Abre o arquivo e lê o header
    FILE* fptr = fopen(filename_bin, "rb+");
    
    if (fptr == NULL) 
        return something_went_wrong(FILE_ERROR, "func7", 10);

    Header header;
    if (read_header(&header, fptr) >= ERROR) 
        return something_went_wrong(ERROR, "func7", 20);

    if (header.status == '0') 
        return something_went_wrong(INCONSISTENT_ERROR, "func7", 30);

    // Percorre as n buscas e guarda os filtros
    char buffer[200];
    int i = 0;
    Filter* filters = malloc(n_updates*sizeof(Filter));
    Filter* updates = malloc(n_updates*sizeof(Filter));

    if (filters == NULL) 
        return something_went_wrong(MEMORY_ERROR, "func7", 40);
    
    if (updates == NULL) 
        return something_went_wrong(MEMORY_ERROR, "func7", 41);

    int filter_result;
    int update_result;

    while((i < n_updates)){
        if(fgets(buffer, 198, stdin) == NULL){
            fclose(fptr);
            free_filters(filters, n_updates);
            free(updates);
            return something_went_wrong(ERROR, "func7", 42);
        }
        filter_result = build_filter(&(filters[i]), buffer);
        
        if(fgets(buffer, 198, stdin) == NULL){
            fclose(fptr);
            free_filters(filters, n_updates);
            free(updates);
            return something_went_wrong(ERROR, "func7", 43);
        }
        update_result = build_filter(&(updates[i]), buffer);

        if (DEBUG >= SHOW_FEW) printf("\nComando[%d]: %s", i+1, buffer);

        
        

        if(update_result >= ERROR){
            fclose(fptr);
            free_filters(filters, n_updates);
            free_filters(updates, n_updates);
            return something_went_wrong(ERROR, "func7", 45);
        }

        if(filter_result >= ERROR){
            fclose(fptr);
            free_filters(filters, n_updates);
            free_filters(updates, n_updates);
            return something_went_wrong(ERROR, "func7", 50);
        }

        if (DEBUG >= SHOW_FEW){
            printf("Filtro[%d]: ", i+1);
            print_filter(&(filters[i]));
            printf("\n\n");
        }   
        i++;
    }

    // Para cada uma das buscas, percorre o arquivo
    Reg reg;
    int found_reg;
    int reg_result;
    int match_result;
    switch_status(&header, fptr);
  

    for (int i = 0; i < n_updates; i++){    // Itera sobre cada busca
        fseek(fptr, HEADER_SIZE, SEEK_SET);
        found_reg = 0;

        for (int j = 0; j < header.next; j++){  // Itera sobre os registros do arquivo
            reg_result = read_reg(&reg, 1, fptr);

            if (reg_result >= ERROR){
                fclose(fptr);
                free_filters(filters, n_updates);
                free_filters(updates, n_updates);
                return something_went_wrong(ERROR, "func7", 60);
            }

            if (reg_result == OK_EMPTY) continue; // Ignora registros deletados

            match_result = reg_matches_filter(&(filters[i]), &reg);
            if (match_result == MATCH){
                if (DEBUG >= SHOW_ALL) {
                    printf("[MATCH] Filtro: "); 
                    print_filter(&(filters[i])); 
                    printf(" Reg: ");
                }

                apply_update(&(updates[i]), &reg, updates[i].m_conditions);  
            
                fseek(fptr, -1*REG_SIZE, SEEK_CUR); 
                write_reg(&reg, fptr);                 
                found_reg = 1;
            }
        }

        if (found_reg == 0) printf("%s", NO_RECORDS);  
    }
    switch_status(&header, fptr);
    write_header(&header, fptr);
    fclose(fptr);
    BinarioNaTela(filename_bin);
    free(filename_bin);
    free_filters(filters, n_updates);
    free_filters(updates, n_updates);

    // Retorna OK
    return OK;
}


