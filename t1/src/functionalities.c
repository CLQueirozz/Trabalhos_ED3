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
        return exit_with_error(MEMORY_ERROR, "func1", 0);
    strcpy(filename_csv, token);

    token = strtok(NULL, "\n\r");  // Nome do arquivo bin
    char *filename_bin = malloc((strlen(token)+1)*sizeof(char));
    if (filename_bin == NULL) {
        free(filename_csv);
        return exit_with_error(MEMORY_ERROR, "func1", 10);
    }

    strcpy(filename_bin, token);

    // Abre os arquivos csv e bin
    FILE* fptr_csv = fopen(filename_csv, "r");
    free(filename_csv);
    if (fptr_csv == NULL){
        free(filename_bin);
        return exit_with_error(FILE_ERROR, "func1", 20);
    }

    FILE* fptr_bin = fopen(filename_bin, "wb");
    if (fptr_bin == NULL){
        free(filename_bin); fclose(fptr_csv);
        return exit_with_error(FILE_ERROR, "func1", 30);
    }

    // Já escreve o Header no arquivo binário e marca como inconsistente
    Header header = create_header('0');
    if (write_header(&header, fptr_bin) >= ERROR){
        free(filename_bin); fclose(fptr_csv); fclose(fptr_bin);
        return exit_with_error(ERROR, "func1", 40);
    }

    // Lê o csv
    char buffer[80];
    Reg reg;
    reg.rem = '0';
    reg.stack = NULL_INT;
    fgets(buffer, 78, fptr_csv);    // Linha de cabeçalho do csv

    while (fgets(buffer, 78, fptr_csv) != NULL){
        if (build_reg_from_csv(buffer, &reg) >= ERROR){
            free(filename_bin); fclose(fptr_csv); fclose(fptr_bin);
            return exit_with_error(ERROR, "func1", 50);
        }

        // Escreve o registro em disco
        if (write_reg(&reg, fptr_bin) >= ERROR) {
            free(filename_bin); fclose(fptr_csv); fclose(fptr_bin);
            return exit_with_error(ERROR, "func1", 60);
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

    return OK;
}


// SELECT * FROM table
int func2(){

    // Lê o nome do arquivo arquivoEntrada.bin do comando
    char* token = strtok(NULL, " \n\r");  // Nome do arquivo

    char* filename_bin = malloc((strlen(token)+2)*sizeof(char));
    if (filename_bin == NULL) 
        return exit_with_error(MEMORY_ERROR, "func2", 0);
    strcpy(filename_bin, token);

    // Abre o arquivo e lê o header
    FILE* fptr = fopen(filename_bin, "rb");
    free(filename_bin);
    if (fptr == NULL) 
        return exit_with_error(FILE_ERROR, "func2", 10);

    Header header;
    if (read_header(&header, fptr) >= ERROR){
        fclose(fptr); return exit_with_error(ERROR, "func2", 20);
    }

    if (header.status == '0'){
        fclose(fptr); return exit_with_error(INCONSISTENT_ERROR, "func2", 30);
    }

    // Percorre o arquivo e lê os registros
    Reg reg;
    int found_record = 0;

    for (int j = 0; j < header.next; j++){  // Itera sobre os registros do arquivo
        int reg_result = read_reg(&reg, 1, fptr);

        if (reg_result >= ERROR){
            fclose(fptr); return exit_with_error(ERROR, "func2", 40);
        }
        
        if (reg_result == OK_EMPTY) continue; // Ignora registros deletados

        print_reg(&reg);
        found_record = 1;
    }

    if (found_record == 0) printf("%s", NO_RECORDS);    
    fclose(fptr);

    return OK;
}


// SELECT * FROM table WHERE ...
int func3(){

    // Separa o comando em arquivoEntrada.bin e n
    char* token = strtok(NULL, " ");  // Nome do arquivo bin
    char *filename_bin = malloc((strlen(token)+2)*sizeof(char));
    if (filename_bin == NULL) 
        return exit_with_error(MEMORY_ERROR, "func3", 0);
    strcpy(filename_bin, token);

    token = strtok(NULL, " \n\r");  // Quantos selects são
    int n_selects = atoi(token);

    // Abre o arquivo binario e lê o header
    FILE* fptr = fopen(filename_bin, "rb");
    free(filename_bin);
    if (fptr == NULL) 
        return exit_with_error(FILE_ERROR, "func3", 10);

    Header header;
    if (read_header(&header, fptr) >= ERROR){
        fclose(fptr);
        return exit_with_error(ERROR, "func3", 20);
    }

    if (header.status == '0') {
        fclose(fptr);
        return exit_with_error(INCONSISTENT_ERROR, "func3", 30);
    }

    // Percorre as n buscas e guarda os filtros
    char buffer[200];
    Filter* filters = malloc(n_selects*sizeof(Filter));
    if (filters == NULL) {
        fclose(fptr);
        return exit_with_error(MEMORY_ERROR, "func3", 40);
    }

    for (int i = 0; i < n_selects; i++){
        if (fgets(buffer, 198, stdin) == NULL){
            fclose(fptr); free_filters(filters, n_selects);
            return exit_with_error(ERROR, "func3", 50);
        }

        if (build_filter(&(filters[i]), buffer) >= ERROR){
            fclose(fptr); free_filters(filters, n_selects);
            return exit_with_error(ERROR, "func3", 60);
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
                fclose(fptr); free_filters(filters, n_selects);
                return exit_with_error(ERROR, "func3", 70);
            }

            if (reg_result == OK_EMPTY) continue; // Ignora registros deletados

            if (reg_matches_filter(&(filters[i]), &reg) == MATCH){
                print_reg(&reg);
                found_reg = 1;
            }
        }

        if (found_reg == 0) printf("%s", NO_RECORDS);
        printf("\n");    
    }
    
    fclose(fptr);
    free_filters(filters, n_selects);

    return OK;
}


// SELECT * FROM table WHERE RRN = ...
int func4(){

     // Separa o comando em arquivoEntrada.bin e RRN
    char* token = strtok(NULL, " ");  // Nome do arquivo
    char *filename_bin = malloc((strlen(token)+2)*sizeof(char));
    if (filename_bin == NULL) 
        return exit_with_error(MEMORY_ERROR, "func4", 0);
    strcpy(filename_bin, token);

    token = strtok(NULL, "\n\r");  // Qual o RRN do registro que deseja buscar
    int rrn = atoi(token);

    // Abre o arquivo e lê o header
    FILE* fptr = fopen(filename_bin, "rb");
    free(filename_bin);

    if (fptr == NULL) 
        return exit_with_error(FILE_ERROR, "func4", 10);

    Header header;
    if (read_header(&header, fptr) >= ERROR) {
        fclose(fptr);
        return exit_with_error(ERROR, "func4", 20);
    }

    if (header.status == '0') {
        fclose(fptr);
        return exit_with_error(INCONSISTENT_ERROR, "func4", 30);
    }

    if (rrn >= header.next){    // RRN inexistente
        printf("%s", NO_RECORDS);
        fclose(fptr);
        return OK_EMPTY;
    }

    int jump = HEADER_SIZE + rrn*REG_SIZE;
    fseek(fptr, jump, SEEK_SET);  // Pula para o RRN desejado

    Reg reg;
    int reg_result = read_reg(&reg, 1, fptr);
    fclose(fptr);

    if (reg_result >= ERROR)
        return exit_with_error(ERROR, "func4", 40);
        
    if (reg_result == OK_EMPTY){    // RRN deletado
        printf("%s", NO_RECORDS);
        return OK_EMPTY;
    }

    if (reg_result == OK){
        print_reg(&reg);
        return OK;
    }
   
    return OK;
}


// DELETE FROM table WHERE ...
int func5(){

    // Separa o comando em arquivoEntrada.bin e n
    char* token = strtok(NULL, " ");  // Nome do arquivo bin
    char *filename_bin = malloc((strlen(token)+2)*sizeof(char));
    if (filename_bin == NULL) 
        return exit_with_error(MEMORY_ERROR, "func5", 0);
    strcpy(filename_bin, token);

    token = strtok(NULL, " \n\r");  // Quantos deletes são
    int n_deletes = atoi(token);

    // Abre o arquivo e lê o header
    FILE* fptr = fopen(filename_bin, "rb+");
    
    if (fptr == NULL) {
        free(filename_bin);
        return exit_with_error(FILE_ERROR, "func5", 10);
    }

    Header header;
    if (read_header(&header, fptr) >= ERROR){
        free(filename_bin); fclose(fptr);
        return exit_with_error(ERROR, "func5", 20);
    }

    if (header.status == '0'){
        free(filename_bin); fclose(fptr);
        return exit_with_error(INCONSISTENT_ERROR, "func5", 30);
    }

    switch_status(&header, fptr);

    // Percorre as n buscas e guarda os filtros
    char buffer[200];
    int i = 0;
    Filter* filters = malloc(n_deletes*sizeof(Filter));
    if (filters == NULL){
        free(filename_bin); fclose(fptr);
        return exit_with_error(MEMORY_ERROR, "func5", 40);
    }

    for (int i = 0; i < n_deletes; i++){
        if (fgets(buffer, 198, stdin) == NULL){
            free(filename_bin); fclose(fptr); free_filters(filters, n_deletes);
            return exit_with_error(ERROR, "func5", 50);
        }

        if(build_filter(&(filters[i]), buffer) >= ERROR){
            free(filename_bin); fclose(fptr); free_filters(filters, n_deletes);
            return exit_with_error(ERROR, "func5", 60);
        }         
    }

    // Para cada uma dos deletes, percorre o arquivo
    Reg reg;

    for (int i = 0; i < n_deletes; i++){    // Itera sobre cada delete
        fseek(fptr, HEADER_SIZE, SEEK_SET);

        for (int j = 0; j < header.next; j++){  // Itera sobre os registros do arquivo
            int reg_result = read_reg(&reg, 1, fptr);

            if (reg_result >= ERROR){
                free(filename_bin); fclose(fptr); free_filters(filters, n_deletes);
                return exit_with_error(ERROR, "func5", 70);
            }

            if (reg_result == OK_EMPTY) continue; // Ignora registros deletados

            if (reg_matches_filter(&(filters[i]), &reg) == MATCH){
                if (stack_rrn(j, &header, fptr) >=  ERROR){
                    free(filename_bin); fclose(fptr); free_filters(filters, n_deletes);
                    return exit_with_error(ERROR, "func5", 80);
                }
                
            }
        }

    }
    header.status = '1';
    write_header(&header, fptr);
    fclose(fptr);
    free_filters(filters, n_deletes);

    BinarioNaTela(filename_bin);
    free(filename_bin);
   
    return OK;
}

// INSERT INTO table (...)
int func6(){

    // Separa o comando em arquivoEntrada.bin e n
    char* token = strtok(NULL, " ");  // Nome do arquivo
    char *filename_bin = malloc((strlen(token)+2)*sizeof(char));
    if (filename_bin == NULL) 
        return exit_with_error(MEMORY_ERROR, "func6", 0);
    strcpy(filename_bin, token);

    token = strtok(NULL, " ");  // Quantos inserts são
    int n_inserts = atoi(token);

    // Abre o arquivo e lê o header
    FILE* fptr = fopen(filename_bin, "rb+");
    
    if (fptr == NULL) {
        free(filename_bin);
        return exit_with_error(FILE_ERROR, "func6", 10);
    }

    Header header;
    if (read_header(&header, fptr) >= ERROR){
        free(filename_bin); fclose(fptr);
        return exit_with_error(ERROR, "func6", 20);
    }

    if (header.status == '0'){
        free(filename_bin); fclose(fptr);
        return exit_with_error(INCONSISTENT_ERROR, "func6", 30);
    }
    switch_status(&header, fptr);

    // Percorre os n registros inseridos
    char buffer[200];
    int i = 0;

    for (int i = 0; i < n_inserts; i++){
        if (fgets(buffer, 198, stdin) == NULL){
            free(filename_bin); fclose(fptr);
            return exit_with_error(ERROR, "func6", 40);
        }

        Reg reg = build_reg_from_stdin(buffer);
        int free_rrn = header.stack; // Pega o RRN livre da pilha

        // Caso onde a pilha não está vazia (insere no topo da pilha)
        if(free_rrn != -1) {
            if(unstack_rrn(free_rrn, &header, fptr) >= ERROR){
                free(filename_bin); fclose(fptr);
                return exit_with_error(ERROR, "func6", 50);
            }

            fseek(fptr, HEADER_SIZE + free_rrn * REG_SIZE, SEEK_SET); // Usa o valor salvo

            if (write_reg(&reg, fptr) >= ERROR){
                free(filename_bin); fclose(fptr);
                return exit_with_error(ERROR, "func6", 60);
            }  
        }

        // Caso onde a pilha está vazia (insere no fim do arquivo)
        else {
            fseek(fptr, 0, SEEK_END);

            if (write_reg(&reg, fptr) >= ERROR){
                free(filename_bin); fclose(fptr);
                return exit_with_error(ERROR, "func6", 70);
            }

            header.next++;
        }
    }
    
    header.status = '1';
    write_header(&header, fptr);    // Atualiza o cabecalho
    fclose(fptr);

    BinarioNaTela(filename_bin);
    free(filename_bin);
    return OK;
}


// UPDATE table SET (...) WHERE (...)
int func7(){
    // Separa o comando em arquivoEntrada.bin e n
    char* token = strtok(NULL, " ");  // Nome do arquivo
    char *filename_bin = malloc((strlen(token)+2)*sizeof(char));
    if (filename_bin == NULL) 
        return exit_with_error(MEMORY_ERROR, "func7", 0);
    strcpy(filename_bin, token);

    token = strtok(NULL, " ");  // Quantos updates são
    int n_updates = atoi(token);

    // Abre o arquivo e lê o header
    FILE* fptr = fopen(filename_bin, "rb+");
    
    if (fptr == NULL) {
        free(filename_bin);
        return exit_with_error(FILE_ERROR, "func7", 10);
    }

    Header header;
    if (read_header(&header, fptr) >= ERROR) {
        free(filename_bin); fclose(fptr);
        return exit_with_error(ERROR, "func7", 20);
    }

    if (header.status == '0') {
        free(filename_bin); fclose(fptr);
        return exit_with_error(INCONSISTENT_ERROR, "func7", 30);
    }

    switch_status(&header, fptr);

    // Percorre as n buscas e guarda os filtros
    char buffer[200];
    Filter* filters = malloc(n_updates*sizeof(Filter));
    Filter* updates = malloc(n_updates*sizeof(Filter));

    if (filters == NULL || updates == NULL) {
        free(filename_bin); fclose(fptr);
        return exit_with_error(MEMORY_ERROR, "func7", 40);
    }

    for (int i = 0; i < n_updates; i++){
        if(fgets(buffer, 198, stdin) == NULL){
            free(filename_bin); fclose(fptr); free_filters(filters, n_updates); free_filters(updates, n_updates);
            return exit_with_error(ERROR, "func7", 50);
        }
        int filter_result = build_filter(&(filters[i]), buffer);
        
        if(fgets(buffer, 198, stdin) == NULL){
            free(filename_bin); fclose(fptr); free_filters(filters, n_updates); free_filters(updates, n_updates);
            return exit_with_error(ERROR, "func7", 60);
        }
        int update_result = build_filter(&(updates[i]), buffer);       

        if(filter_result >= ERROR || update_result >= ERROR){
            free(filename_bin); fclose(fptr); free_filters(filters, n_updates); free_filters(updates, n_updates);
            return exit_with_error(ERROR, "func7", 70);
        }
    }

    // Para cada uma das buscas, percorre o arquivo
    Reg reg;
  
    for (int i = 0; i < n_updates; i++){    // Itera sobre cada busca
        fseek(fptr, HEADER_SIZE, SEEK_SET);

        for (int j = 0; j < header.next; j++){  // Itera sobre os registros do arquivo
            int reg_result = read_reg(&reg, 1, fptr);

            if (reg_result >= ERROR){
                free(filename_bin); fclose(fptr); free_filters(filters, n_updates); free_filters(updates, n_updates);
                return exit_with_error(ERROR, "func7", 80);
            }

            if (reg_result == OK_EMPTY) continue; // Ignora registros deletados

            if (reg_matches_filter(&(filters[i]), &reg) == MATCH){
                apply_update(&(updates[i]), &reg);  
                fseek(fptr, -1*REG_SIZE, SEEK_CUR); 
                write_reg(&reg, fptr);
            }
        }

    }
    header.status = '1';
    write_header(&header, fptr);
    fclose(fptr);
    free_filters(filters, n_updates);
    free_filters(updates, n_updates);

    BinarioNaTela(filename_bin);
    free(filename_bin);

    return OK;
}


