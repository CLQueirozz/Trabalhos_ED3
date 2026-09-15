//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "functionalities.h"


// CREATE TABLE
void func1(){

    // Separa o comando em arquivoEntrada.csv arquivoSaida.bin
    char* token;
    
    token = strtok(NULL, " ");  // Nome do arquivo csv
    char filename_csv[30];
    strcpy(filename_csv, token);

    token = strtok(NULL, " \n\r");  // Nome do arquivo bin
    char filename_bin[30];
    strcpy(filename_bin, token);

    // Abre os arquivos csv e bin
    FILE* fptr_csv = fopen(filename_csv, "r");
    if (fptr_csv == NULL) 
        exit_with_error(fptr_csv);
    
    FILE* fptr_bin = fopen(filename_bin, "wb");
    if (fptr_bin == NULL) 
        exit_with_error(fptr_csv);
    
    // Já escreve o Header no arquivo binário como inconsistente
    Header header = create_header('0');
    if (write_header(&header, fptr_bin) >= ERROR){
        fclose(fptr_csv); exit_with_error(fptr_bin);
    }

    // Lê o csv
    char buffer[80];
    Reg reg;
    reg.rem = '0';
    reg.stack = NULL_INT;
    fgets(buffer, 78, fptr_csv);    // Linha de cabeçalho do csv

    while (fgets(buffer, 78, fptr_csv) != NULL){
        // Converte a linha do csv em um registro
        if (build_reg_from_csv(buffer, &reg) >= ERROR){
            fclose(fptr_csv); exit_with_error(fptr_bin);
        }

        // Escreve o registro em disco
        if (write_reg(&reg, fptr_bin) >= ERROR) {
            fclose(fptr_csv); exit_with_error(fptr_bin);
        }
        
        header.next++;  // Atualiza o proximo RRN disponivel
    }

    header.status = '1';
    header.pair_count = header.next;
    write_header(&header, fptr_bin);    // Atualiza o cabecalho

    fclose(fptr_csv);
    fclose(fptr_bin);

    BinarioNaTela(filename_bin);
}


// SELECT * FROM table
void func2(){

    // Lê o nome do arquivo arquivoEntrada.bin do comando
    char* token = strtok(NULL, " \n\r");  // Nome do arquivo
    char filename_bin[30];
    strcpy(filename_bin, token);

    // Abre o arquivo e lê o header
    FILE* fptr = fopen(filename_bin, "rb");
    if (fptr == NULL) 
        exit_with_error(fptr);

    Header header;
    if (read_header(&header, fptr) >= ERROR)
        exit_with_error(fptr);
    
    // Percorre o arquivo e lê os registros
    Reg reg;
    int found_record = 0;

    for (int j = 0; j < header.next; j++){  // Itera sobre os registros do arquivo
        int reg_result = read_reg(&reg, 1, fptr);

        if (reg_result >= ERROR)
            exit_with_error(fptr);
        
        if (reg_result == OK_EMPTY) continue; // Ignora registros deletados

        print_reg(&reg);
        found_record = 1;
    }

    if (found_record == 0) 
        printf("%s", NO_RECORDS);

    fclose(fptr);
}


// SELECT * FROM table WHERE ...
void func3(){

    // Separa o comando em arquivoEntrada.bin e n
    char* token = strtok(NULL, " ");  // Nome do arquivo bin
    char filename_bin[30];
    strcpy(filename_bin, token);

    token = strtok(NULL, " \n\r");  // Quantos selects são
    int n_selects = atoi(token);

    // Abre o arquivo binario e lê o header
    FILE* fptr = fopen(filename_bin, "rb");
    if (fptr == NULL) 
        exit_with_error(fptr);

    Header header;
    if (read_header(&header, fptr) >= ERROR)
        exit_with_error(fptr);
    
    // Percorre as n buscas e guarda os filtros
    char buffer[200];
    Filter* filters = malloc(n_selects*sizeof(Filter));
    if (filters == NULL)
        exit_with_error(fptr);

    for (int i = 0; i < n_selects; i++){
        // Lê o filtro da tela e converte em um struct filter
        if (fgets(buffer, 198, stdin) == NULL || build_filter_from_stdin(&(filters[i]), buffer) >= ERROR){
            free_filters(filters, n_selects); exit_with_error(fptr);
        }
    }

    // Para cada uma das buscas, percorre o arquivo
    Reg reg;

    for (int i = 0; i < n_selects; i++){    // Itera sobre cada busca
        fseek(fptr, HEADER_SIZE, SEEK_SET);
        int found_reg = 0;

        for (int j = 0; j < header.next; j++){  // Itera sobre os registros do arquivo
            int reg_result = read_reg(&reg, 1, fptr);

            if (reg_result >= ERROR){
                free_filters(filters, n_selects); exit_with_error(fptr);
            }

            if (reg_result == OK_EMPTY) continue; // Ignora registros deletados

            if (reg_matches_filter(&(filters[i]), &reg) == MATCH){
                print_reg(&reg);
                found_reg = 1;
            }
        }

        if (found_reg == 0) 
            printf("%s", NO_RECORDS);

        printf("\n");    
    }
    
    fclose(fptr);
    free_filters(filters, n_selects);
}


// SELECT * FROM table WHERE RRN = ...
void func4(){

     // Separa o comando em arquivoEntrada.bin e RRN
    char* token = strtok(NULL, " ");  // Nome do arquivo
    char filename_bin[30];
    strcpy(filename_bin, token);

    token = strtok(NULL, "\n\r");  // Qual o RRN do registro que deseja buscar
    int rrn = atoi(token);

    // Abre o arquivo e lê o header
    FILE* fptr = fopen(filename_bin, "rb");

    if (fptr == NULL) 
        exit_with_error(fptr);

    Header header;
    if (read_header(&header, fptr) >= ERROR)
        exit_with_error(fptr);

    if (rrn >= header.next){    // RRN inexistente
        printf("%s", NO_RECORDS);
        fclose(fptr);
        return;
    }

    int jump = HEADER_SIZE + rrn*REG_SIZE;
    fseek(fptr, jump, SEEK_SET);  // Pula para o RRN desejado

    Reg reg;
    int reg_result = read_reg(&reg, 1, fptr);

    if (reg_result >= ERROR)
        exit_with_error(fptr);
    
    fclose(fptr);

    if (reg_result == OK_EMPTY){    // RRN deletado
        printf("%s", NO_RECORDS);
        return;
    }

    print_reg(&reg);   
}


// DELETE FROM table WHERE ...
void func5(){

    // Separa o comando em arquivoEntrada.bin e n
    char* token = strtok(NULL, " ");  // Nome do arquivo bin
    char filename_bin[30];
    strcpy(filename_bin, token);

    token = strtok(NULL, " \n\r");  // Quantos deletes são
    int n_deletes = atoi(token);

    // Abre o arquivo, lê o header, troca para inconsistente
    FILE* fptr = fopen(filename_bin, "rb+");
    
    if (fptr == NULL)
        exit_with_error(fptr);

    Header header;
    if (read_header(&header, fptr) >= ERROR || set_inconsistent_status(&header, fptr) >= ERROR)
        exit_with_error(fptr);

    // Percorre as n buscas e guarda os filtros
    char buffer[200];
    int i = 0;
    Filter* filters = malloc(n_deletes*sizeof(Filter));
    if (filters == NULL)
        exit_with_error(fptr);
    
    for (int i = 0; i < n_deletes; i++){
        // Lê o filtro da tela e converte em um struct filter
        if (fgets(buffer, 198, stdin) == NULL || build_filter_from_stdin(&(filters[i]), buffer) >= ERROR){
            free_filters(filters, n_deletes); exit_with_error(fptr);
        }
    }

    // Para cada uma dos deletes, percorre o arquivo
    Reg reg;

    for (int i = 0; i < n_deletes; i++){    // Itera sobre cada delete
        fseek(fptr, HEADER_SIZE, SEEK_SET);

        for (int j = 0; j < header.next; j++){  // Itera sobre os registros do arquivo
            int reg_result = read_reg(&reg, 1, fptr);

            if (reg_result >= ERROR){
                free_filters(filters, n_deletes); exit_with_error(fptr);
            }

            if (reg_result == OK_EMPTY) continue; // Ignora registros deletados

            // Verifica se o filtro bate com o registro lido, e caso sim, deleta ele
            if (reg_matches_filter(&(filters[i]), &reg) == MATCH && stack_rrn(j, &header, fptr) >= ERROR){
                free_filters(filters, n_deletes); exit_with_error(fptr);
            }
        }
    }

    header.status = '1';
    write_header(&header, fptr);    // Atualiza o cabeçalho
    fclose(fptr);
    free_filters(filters, n_deletes);

    BinarioNaTela(filename_bin);
}

// INSERT INTO table (...)
void func6(){

    // Separa o comando em arquivoEntrada.bin e n
    char* token = strtok(NULL, " ");  // Nome do arquivo
    char filename_bin[30];
    strcpy(filename_bin, token);

    token = strtok(NULL, " ");  // Quantos inserts são
    int n_inserts = atoi(token);

    // Abre o arquivo, lê o header, troca para inconsistente
    FILE* fptr = fopen(filename_bin, "rb+");
    
    if (fptr == NULL)
        exit_with_error(fptr);

    Header header;
    if (read_header(&header, fptr) >= ERROR || set_inconsistent_status(&header, fptr) >= ERROR)
        exit_with_error(fptr);

    // Percorre os n registros inseridos
    char buffer[200];
    int i = 0;

    for (int i = 0; i < n_inserts; i++){
        if (fgets(buffer, 198, stdin) == NULL)
            exit_with_error(fptr);

        Reg reg = build_reg_from_stdin(buffer);
        int free_rrn = header.stack; // Pega o RRN livre da pilha

        // Caso onde a pilha não está vazia (insere no topo da pilha)
        if(free_rrn != -1) {
            if(unstack_rrn(free_rrn, &header, fptr) >= ERROR)
                exit_with_error(fptr);

            fseek(fptr, HEADER_SIZE + free_rrn * REG_SIZE, SEEK_SET); // Usa o valor salvo

            if (write_reg(&reg, fptr) >= ERROR)
                exit_with_error(fptr);
        }

        // Caso onde a pilha está vazia (insere no fim do arquivo)
        else {
            fseek(fptr, 0, SEEK_END);

            if (write_reg(&reg, fptr) >= ERROR)
                exit_with_error(fptr);

            header.next++;
        }
    }
    
    header.status = '1';
    write_header(&header, fptr);    // Atualiza o cabecalho
    fclose(fptr);

    BinarioNaTela(filename_bin);
}


// UPDATE table SET (...) WHERE (...)
void func7(){
    // Separa o comando em arquivoEntrada.bin e n
    char* token = strtok(NULL, " ");  // Nome do arquivo
    char filename_bin[30];
    strcpy(filename_bin, token);

    token = strtok(NULL, " ");  // Quantos updates são
    int n_updates = atoi(token);

    // Abre o arquivo, lê o header, troca para inconsistente
    FILE* fptr = fopen(filename_bin, "rb+");
    
    if (fptr == NULL)
        exit_with_error(fptr);

    Header header;
    if (read_header(&header, fptr) >= ERROR || set_inconsistent_status(&header, fptr) >= ERROR)
        exit_with_error(fptr);

    // Percorre as n buscas e guarda quais registros devem ser modificados (filters) 
    // e o que deve ser modificado neles (updates)
    char buffer[200];
    Filter* filters = malloc(n_updates*sizeof(Filter));
    Filter* updates = malloc(n_updates*sizeof(Filter));

    if (filters == NULL || updates == NULL)
        exit_with_error(fptr);

    for (int i = 0; i < n_updates; i++){
        if(fgets(buffer, 198, stdin) == NULL){
            free_filters(filters, n_updates); free_filters(updates, n_updates); exit_with_error(fptr);
        }
        int filter_result = build_filter_from_stdin(&(filters[i]), buffer);
        
        if(fgets(buffer, 198, stdin) == NULL){
            free_filters(filters, n_updates); free_filters(updates, n_updates); exit_with_error(fptr);
        }
        int update_result = build_filter_from_stdin(&(updates[i]), buffer);       

        if(filter_result >= ERROR || update_result >= ERROR){
            free_filters(filters, n_updates); free_filters(updates, n_updates); exit_with_error(fptr);
        }
    }

    // Para cada uma das buscas, percorre o arquivo
    Reg reg;
  
    for (int i = 0; i < n_updates; i++){    // Itera sobre cada busca
        fseek(fptr, HEADER_SIZE, SEEK_SET);

        for (int j = 0; j < header.next; j++){  // Itera sobre os registros do arquivo
            int reg_result = read_reg(&reg, 1, fptr);

            if (reg_result >= ERROR){
                free_filters(filters, n_updates); free_filters(updates, n_updates); exit_with_error(fptr);
            }

            if (reg_result == OK_EMPTY) continue; // Ignora registros deletados

            if (reg_matches_filter(&(filters[i]), &reg) == MATCH){
                build_reg_from_update(&(updates[i]), &reg);  
                fseek(fptr, -1*REG_SIZE, SEEK_CUR);
                if (write_reg(&reg, fptr) >= ERROR){
                    free_filters(filters, n_updates); free_filters(updates, n_updates); exit_with_error(fptr);
                }
            }
        }
    }
    header.status = '1';
    write_header(&header, fptr);    // Atualiza o cabeçalho
    fclose(fptr);
    free_filters(filters, n_updates);
    free_filters(updates, n_updates);

    BinarioNaTela(filename_bin);
}
