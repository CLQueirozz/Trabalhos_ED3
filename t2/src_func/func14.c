//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "func14.h"


// UPDATE table SET {...} WHERE {...}
void func14(){

    // Separa o comando em arquivoEntrada.bin, arquivoIndicePrimario.bin e n
    char* token = strtok(NULL, " ");
    char filename_pops[30];
    strcpy(filename_pops, token);

    token = strtok(NULL, " ");
    char filename_index[30];
    strcpy(filename_index, token);

    token = strtok(NULL, " \n\r");
    int n_updates = atoi(token);

    // Abre os arquivos, lê o headers, marca-os como inconsistente
    FILE* fptr_pops = NULL;
    HeaderPoPs hp;
    FILE* fptr_index = NULL;
    HeaderIndex hi;

    if (initialize_pops_file(&fptr_pops, filename_pops, &hp, "rb+") >= ERROR)
        exit_14(fptr_pops, fptr_index, NULL, NULL, NULL, -1, 10);

    if (initialize_index_file(&fptr_index, filename_index, &hi, "rb+") >= ERROR)
        exit_14(fptr_pops, fptr_index, NULL, NULL, NULL, -1, 20);
        
    // Percorre as n buscas e guarda quais registros devem ser modificados (filters)
    // e o que deve ser modificado neles (updates)
    char buffer[200];
    Filter* filters = malloc(n_updates*sizeof(Filter));
    Filter* updates = malloc(n_updates*sizeof(Filter));

    if (filters == NULL || updates == NULL)
        exit_14(fptr_pops, fptr_index, NULL, filters, updates, n_updates, 30);

    for (int i = 0; i < n_updates; i++){
        if(build_filter_from_stdin(&(filters[i])) >= ERROR || build_filter_from_stdin(&(updates[i])) >= ERROR)
            exit_14(fptr_pops, fptr_index, NULL, filters, updates, n_updates, 40);
    }

    // Constrói a lista encadeada de indices a partir do arquivo PoPs
    Node* begin = NULL;
    if (create_list(&begin, &hp, fptr_pops) >= ERROR)
        exit_14(fptr_pops, fptr_index, begin, filters, updates, n_updates, 50);

    // Itera sobre cada update
    RegPoPs old_rp;
    long int offset;
    long int cursor;
  
    for (int i = 0; i < n_updates; i++){

        // Busca com o indice
        if (filters[i].has_id == 1){
            int filter_idpops = get_filter_id_pops(&filters[i]);
            offset = get_offset_from_list(&begin, filter_idpops);

            // Ignora registros deletados
            if (offset == OK_EMPTY)
                continue;

            fseek(fptr_pops, offset, SEEK_SET);
            if (read_reg_pops(&old_rp, fptr_pops) >= ERROR)
                exit_14(fptr_pops, fptr_index, begin, filters, updates, n_updates, 60);
            
            if (reg_pops_matches_filter(&(filters[i]), &old_rp) == MATCH){
                if (update_regpops(&old_rp, &hp, fptr_pops, &(updates[i]), begin, offset) >= ERROR)
                    exit_14(fptr_pops, fptr_index, begin, filters, updates, n_updates, 70);
            }
        }

        // Itera sobre os registros do arquivo
        else{
            fseek(fptr_pops, HEADER_POPS_SIZE, SEEK_SET);
            int total_regs = hp.num_pops + hp.removed_count;
            cursor = HEADER_POPS_SIZE;

            for (int j = 0; j < total_regs; j++){
                fseek(fptr_pops, cursor, SEEK_SET);
                int reg_result = read_reg_pops(&old_rp, fptr_pops);

                if (reg_result >= ERROR)
                    exit_14(fptr_pops, fptr_index, begin, filters, updates, n_updates, 80);

                offset = cursor;            // Byteoffset para o registro que acabamos de ler
                cursor += old_rp.regSize;   // Byteoffset para o próximo registro do arquivo

                // Ignora registros deletados
                if (reg_result == OK_EMPTY) 
                    continue;

                if (reg_pops_matches_filter(&(filters[i]), &old_rp) == MATCH){
                    if (update_regpops(&old_rp, &hp, fptr_pops, &(updates[i]), begin, offset) >= ERROR)
                        exit_14(fptr_pops, fptr_index, begin, filters, updates, n_updates, 90);
                }

            }
        }
    }

    // Reescreve o arquivo de indices atualizado
    if (save_list(begin, &hi, filename_index, fptr_index) >= ERROR)
        exit_14(fptr_pops, fptr_index, begin, filters, updates, n_updates, 100);

    // Atualiza o cabeçalho do arquivo pops
    hp.status = '1';
    if (write_header_pops(&hp, fptr_pops) >= ERROR)
        exit_14(fptr_pops, fptr_index, begin, filters, updates, n_updates, 110);
    
    free_list(begin);
    free_filters(filters, n_updates); 
    free_filters(updates, n_updates);
    fclose(fptr_pops);
    fclose(fptr_index);

    BinarioNaTela(filename_pops);
    BinarioNaTela(filename_index);
}


// Rotina de saida antecipada da func14
void exit_14(FILE* fptr_pops, FILE* fptr_index, Node* begin, Filter* filters, Filter* updates, int n_updates, int error_place){
    if (begin != NULL) free_list(begin);
    if (filters != NULL) free_filters(filters, n_updates); 
    if (updates != NULL) free_filters(updates, n_updates);
    exit_with_error(fptr_pops, fptr_index, error_place);
}
