//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "func7.h"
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
