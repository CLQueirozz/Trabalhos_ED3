//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "func12.h"


// DELETE FROM PoPs WHERE {...}
void func12(){

    // Separa o comando em arquivoEntrada.bin, arquivoIndicePrimario.bin e n
    char* token = strtok(NULL, " ");    // Nome do arquivo pops
    char filename_pops[30];
    strcpy(filename_pops, token);

    token = strtok(NULL, " ");          // Nome do arquivo index
    char filename_index[30];
    strcpy(filename_index, token);

    token = strtok(NULL, " \n\r");      // Quantos deletes são
    int n_deletes = atoi(token);

    // Abre os arquivos, lê o headers, troca-os para inconsistente
    FILE* fptr_pops = NULL;
    HeaderPoPs hp;
    FILE* fptr_index = NULL;
    HeaderIndex hi;

    if (initialize_pops_file(&fptr_pops, filename_pops, &hp, "rb+") >= ERROR)
        exit_12(fptr_pops, fptr_index, NULL, NULL, -1, 10);

    if (initialize_index_file(&fptr_index, filename_index, &hi, "rb+") >= ERROR)
        exit_12(fptr_pops, fptr_index, NULL, NULL, -1, 20);

    // Percorre os n deletes e guarda os filtros
    Filter* filters = malloc(n_deletes*sizeof(Filter));
    if (filters == NULL)
        exit_12(fptr_pops, fptr_index, NULL, NULL, -1, 30);

    for (int i = 0; i < n_deletes; i++){
        // Lê o filtro da tela e converte em um struct filter
        if (build_filter_from_stdin(&(filters[i])) >= ERROR)
            exit_12(fptr_pops, fptr_index, NULL, filters, n_deletes, 40);
    }

    // Constrói a lista encadeada de indices a partir do arquivo PoPs
    Node* begin = NULL;
    if (create_list(&begin, &hp, fptr_pops) >= ERROR)
        exit_12(fptr_pops, fptr_index, begin, filters, n_deletes, 50);

    // Para cada uma das buscas, percorre o arquivo ou usa os indices
    RegPoPs rp;
    long int cursor;
    long int offset;

    // Itera sobre cada delete
    for (int i = 0; i < n_deletes; i++){

        // Busca com o indice
        if (filters[i].has_id == 1){
            int filter_idpops = get_filter_id_pops(&filters[i]);
            offset = get_offset_from_list(&begin, filter_idpops);

            // Ignora registros deletados
            if (offset == OK_EMPTY) 
                continue;

            fseek(fptr_pops, offset, SEEK_SET);
            if (read_reg_pops(&rp, fptr_pops) >= ERROR)
                exit_12(fptr_pops, fptr_index, begin, filters, n_deletes, 60);
            
            // Se o registro corresponder ao filtro, remove do arquivo de dados e da lista de indices
            if (reg_pops_matches_filter(&(filters[i]), &rp) == MATCH){
                if (remove_from_pops(&rp, offset, &hp, fptr_pops) >= ERROR)
                    exit_12(fptr_pops, fptr_index, NULL, filters, n_deletes, 70);

                remove_from_list(&begin, rp.idPoPs);
            }
        }
            
        // Itera sobre os registros do arquivo
        else{
            cursor = HEADER_POPS_SIZE;
            fseek(fptr_pops, cursor, SEEK_SET);

            for (int j = 0; j < hp.num_pops + hp.removed_count; j++){

                int reg_result = read_reg_pops(&rp, fptr_pops);
                if (reg_result >= ERROR)
                    exit_12(fptr_pops, fptr_index, NULL, filters, n_deletes, 80);

                offset = cursor;    // Byteoffset para o registro que acabamos de ler
                cursor+=rp.regSize; // Byteoffset para o próximo registro do arquivo

                // Ignora registros deletados
                if (reg_result == OK_EMPTY)
                    continue; 
                
                // Se o registro corresponder ao filtro, remove do arquivo de dados e da lista de indices
                if (reg_pops_matches_filter(&(filters[i]), &rp) == MATCH){
                    if (remove_from_pops(&rp, offset, &hp, fptr_pops) >= ERROR)
                        exit_12(fptr_pops, fptr_index, NULL, filters, n_deletes, 90);

                    remove_from_list(&begin, rp.idPoPs);
                }
            }
        }   
    }
    
    // Reescreve o arquivo de indices atualizado
    if (save_list(begin, &hi, filename_index, fptr_index) >= ERROR)
        exit_12(fptr_pops, fptr_index, NULL, filters, n_deletes, 100);

    // Atualiza o cabeçalho do arquivo pops
    hp.status = '1';
    if (write_header_pops(&hp, fptr_pops) >= ERROR)
        exit_12(fptr_pops, fptr_index, NULL, filters, n_deletes, 110);

    free_filters(filters, n_deletes);
    free_list(begin);
    fclose(fptr_pops);
    fclose(fptr_index);

    BinarioNaTela(filename_pops);
    BinarioNaTela(filename_index);
}


// Rotina de saida antecipada da func12
void exit_12(FILE* fptr_pops, FILE* fptr_index, Node* begin, Filter* filters, int n_deletes, int error_place){
    if (begin != NULL) free_list(begin);
    if (filters != NULL) free_filters(filters, n_deletes); 
    exit_with_error(fptr_pops, fptr_index, error_place);
}
