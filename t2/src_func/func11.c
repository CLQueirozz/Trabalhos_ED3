//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "func11.h"


// SELECT * FROM PoPs WHERE {...}
void func11(){

    // Separa o comando em arquivoEntrada.bin, arquivoIndicePrimario.bin e n
    char* token = strtok(NULL, " ");    // Nome do arquivo pops bin
    char filename_pops[30];
    strcpy(filename_pops, token);

    token = strtok(NULL, " ");          // Nome do arquivo pops bin
    char filename_index[30];
    strcpy(filename_index, token);

    token = strtok(NULL, " \n\r");      // Quantos selects são
    int n_selects = atoi(token);

    // Abre os arquivos, lê o headers
    FILE* fptr_pops = NULL;
    HeaderPoPs hp;
    FILE* fptr_index = NULL;
    HeaderIndex hi;

    if (initialize_pops_file(&fptr_pops, filename_pops, &hp, "rb") >= ERROR)
        exit_11(fptr_pops, fptr_index, NULL, NULL, -1, 10);

    if (initialize_index_file(&fptr_index, filename_index, &hi, "rb") >= ERROR)
        exit_11(fptr_pops, fptr_index, NULL, NULL, -1, 20);

    // Percorre as n buscas e guarda os filtros
    Filter* filters = malloc(n_selects*sizeof(Filter));
    if (filters == NULL)
        exit_11(fptr_pops, fptr_index, NULL, filters, n_selects, 30);

    for (int i = 0; i < n_selects; i++){
        // Lê o filtro da tela e converte em um struct filter
        if (build_filter_from_stdin(&(filters[i])) >= ERROR)
            exit_11(fptr_pops, fptr_index, NULL, filters, n_selects, 40);
    }

    // Constrói a lista encadeada de indices a partir do arquivo PoPs
    Node* begin = NULL;
    if (create_list(&begin, &hp, fptr_pops) >= ERROR)
        exit_11(fptr_pops, fptr_index, begin, filters, n_selects, 50);

    // Para cada uma das buscas, percorre o arquivo
    RegPoPs rp;
    for (int i = 0; i < n_selects; i++){    // Itera sobre cada busca
        int found_reg = 0;

        // Busca com o indice
        if (filters[i].has_id == 1){
            int filter_idpops = get_filter_id_pops(&filters[i]);
            int byteoffset = get_offset_from_list(&begin, filter_idpops);

            // Pula registros deletados
            if (byteoffset == OK_EMPTY) {
                printf("%s\n", NO_RECORDS); 
                continue;
            }

            fseek(fptr_pops, byteoffset, SEEK_SET);
            if (read_reg_pops(&rp, fptr_pops) >= ERROR)
                exit_11(fptr_pops, fptr_index, begin, filters, n_selects, 60);

            if (reg_pops_matches_filter(&(filters[i]), &rp) == MATCH){
                print_reg_pops(&rp);
                found_reg = 1;
            }
        }
            
        // Itera sobre os registros do arquivo
        else{
            fseek(fptr_pops, HEADER_POPS_SIZE, SEEK_SET);
            for (int j = 0; j < hp.num_pops + hp.removed_count; j++){

                int read_reg_result = read_reg_pops(&rp, fptr_pops);

                if (read_reg_result >= ERROR)
                    exit_11(fptr_pops, fptr_index, begin, filters, n_selects, 70);

                // Ignora registros deletados
                if (read_reg_result == OK_EMPTY) 
                    continue;

                if (reg_pops_matches_filter(&(filters[i]), &rp) == MATCH){
                    print_reg_pops(&rp);
                    found_reg = 1;
                }
            }
        }

        if (found_reg == 0) 
            printf("%s", NO_RECORDS);

        printf("\n");    
    }
    
    free_filters(filters, n_selects);
    free_list(begin);
    fclose(fptr_pops);
    fclose(fptr_index);
}


// Rotina de saida antecipada da func11
void exit_11(FILE* fptr_pops, FILE* fptr_index, Node* begin, Filter* filters, int n_selects, int error_place){
    if (begin != NULL) free_list(begin);
    if (filters != NULL) free_filters(filters, n_selects); 
    exit_with_error(fptr_pops, fptr_index, error_place);
}