//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "func12.h"


// DELETE FROM table WHERE ...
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
    FILE* fptr_pops;
    HeaderPoPs hp;
    FILE* fptr_index;
    HeaderIndex hi;

    if (initialize_pops_file(&fptr_pops, filename_pops, &hp, "rb+") >= ERROR)
        exit_12(fptr_pops, fptr_index, NULL, NULL, -1, 10);

    if (initialize_index_file(&fptr_index, filename_index, &hi, "rb") >= ERROR)
        exit_12(fptr_pops, fptr_index, NULL, NULL, -1, 20);

    // Percorre os n deletes e guarda os filtros
    char buffer[200];
    Filter* filters = malloc(n_deletes*sizeof(Filter));
    if (filters == NULL)
        exit_12(fptr_pops, fptr_index, NULL, NULL, -1, 20);

    for (int i = 0; i < n_deletes; i++){
        // Lê o filtro da tela e converte em um struct filter
        if (fgets(buffer, 198, stdin) == NULL || build_filter_from_stdin(&(filters[i]), buffer) >= ERROR)
            exit_12(fptr_pops, fptr_index, NULL, filters, n_deletes, 30);
    }

    Node* begin = create_list(&hp, fptr_pops);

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
            if (offset == OK_EMPTY) // Ignora registros deletados
                continue;

            fseek(fptr_pops, offset, SEEK_SET);
            if (read_reg_pops(&rp, fptr_pops) >= ERROR)
                exit_12(fptr_pops, fptr_index, begin, filters, n_deletes, 40);
            
            // Se o registro corresponder ao filtro, remove do arquivo de dados e da lista de indices
            if (reg_pops_matches_filter(&(filters[i]), &rp) == MATCH){
                if (remove_from_pops(&rp, offset, &hp, fptr_pops) >= ERROR)
                    exit_12(fptr_pops, fptr_index, NULL, filters, n_deletes, 50);

                remove_from_list(&begin, rp.idPoPs);
            }
        }
            
        // Itera sobre os registros do arquivo
        else{
            long int cursor = HEADER_POPS_SIZE;

            for (int j = 0; j < hp.num_pops + hp.removed_count; j++){
                fseek(fptr_pops, cursor, SEEK_SET);

                int reg_result = read_reg_pops(&rp, fptr_pops);
                if (reg_result >= ERROR)
                    exit_12(fptr_pops, fptr_index, NULL, filters, n_deletes, 60);

                offset = cursor;
                cursor+=rp.regSize;

                if (reg_result == OK_EMPTY) // Ignora registros deletados
                    continue; 
                
                // Se o registro corresponder ao filtro, remove do arquivo de dados e da lista de indices
                if (reg_pops_matches_filter(&(filters[i]), &rp) == MATCH){
                    if (remove_from_pops(&rp, offset, &hp, fptr_pops) >= ERROR)
                        exit_12(fptr_pops, fptr_index, NULL, filters, n_deletes, 70);

                    remove_from_list(&begin, rp.idPoPs);
                }
            }
        }   
    }
    
    // Reescreve o arquivo de indices atualizado
    if (rewrite_list(begin, &hi, filename_index, fptr_index) >= ERROR)
        exit_12(fptr_pops, fptr_index, NULL, filters, n_deletes, 80);

    // Atualiza o cabeçalho do arquivo pops
    hp.status = '1';
    if (write_header_pops(&hp, fptr_pops) >= ERROR)
        exit_12(fptr_pops, fptr_index, NULL, filters, n_deletes, 90);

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
