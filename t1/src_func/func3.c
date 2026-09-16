//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "func3.h"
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

