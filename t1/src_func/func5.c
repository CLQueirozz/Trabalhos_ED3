//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "func5.h"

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
