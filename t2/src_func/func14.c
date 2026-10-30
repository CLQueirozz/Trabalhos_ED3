//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "func14.h"


// UPDATE table SET (...) WHERE (...)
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
    FILE* fptr_pops;
    HeaderPoPs hp;
    FILE* fptr_index;
    HeaderIndex hi;

    if (initialize_files(&fptr_pops, filename_pops, &hp, &fptr_index, filename_index, &hi, '0') >= ERROR)
        exit_14(fptr_pops, fptr_index, NULL, NULL, NULL, -1, 10);

    // Percorre as n buscas e guarda quais registros devem ser modificados (filters)
    // e o que deve ser modificado neles (updates)
    char buffer[200];
    Filter* filters = malloc(n_updates*sizeof(Filter));
    Filter* updates = malloc(n_updates*sizeof(Filter));

    if (filters == NULL || updates == NULL)
        exit_14(fptr_pops, fptr_index, NULL, filters, updates, n_updates, 20);

    for (int i = 0; i < n_updates; i++){
        if((fgets(buffer, 198, stdin) == NULL) || (build_filter_from_stdin(&(filters[i]), buffer) >= ERROR))
            exit_14(fptr_pops, fptr_index, NULL, filters, updates, n_updates, 30);

        if((fgets(buffer, 198, stdin) == NULL) || (build_filter_from_stdin(&(updates[i]), buffer) >= ERROR))
            exit_14(fptr_pops, fptr_index, NULL, filters, updates, n_updates, 40);
    }

    // Itera sobre cada update
    RegPoPs new_rp;
    RegPoPs old_rp;
    long int offset;
    long int cursor;

    Node* begin = create_list(&hp, fptr_pops);
  
    for (int i = 0; i < n_updates; i++){

        // Busca com o indice
        if (filters[i].has_id == 1){
            int filter_idpops = get_filter_id_pops(&filters[i]);
            offset = get_offset_from_list(&begin, filter_idpops);
            if (offset == OK_EMPTY) continue; // Ignora registros deletados

            fseek(fptr_pops, offset, SEEK_SET);
            if (read_reg_pops(&old_rp, fptr_pops) >= ERROR)
                exit_14(fptr_pops, fptr_index, begin, filters, updates, n_updates, 50);
            
            if ((reg_pops_matches_filter(&(filters[i]), &old_rp) == MATCH) && (update_regpops(&old_rp, &hp, fptr_pops, &(updates[i]), begin, offset) >= ERROR))
                exit_14(fptr_pops, fptr_index, begin, filters, updates, n_updates, 60);
        }

        // Itera sobre os registros do arquivo
        else{
            fseek(fptr_pops, HEADER_POPS_SIZE, SEEK_SET);
            int total_regs = hp.num_pops+hp.removed_count;
            cursor = HEADER_POPS_SIZE;

            for (int j = 0; j < total_regs; j++){
                fseek(fptr_pops, cursor, SEEK_SET);
                int reg_result = read_reg_pops(&old_rp, fptr_pops);

                if (reg_result >= ERROR)
                    exit_14(fptr_pops, fptr_index, begin, filters, updates, n_updates, 70);

                offset = cursor;
                cursor += old_rp.regSize;

                if (reg_result == OK_EMPTY) continue; // Ignora registros deletados

                if ((reg_pops_matches_filter(&(filters[i]), &old_rp) == MATCH) && (update_regpops(&old_rp, &hp, fptr_pops, &(updates[i]), begin, offset) >= ERROR))
                    exit_14(fptr_pops, fptr_index, begin, filters, updates, n_updates, 80);

            }
        }
    }

    // Reescreve o arquivo de indices atualizado
    if (rewrite_list(begin, &hi, filename_index, fptr_index) >= ERROR)
        exit_14(fptr_pops, fptr_index, begin, filters, updates, n_updates, 90);

    // Atualiza o cabeçalho do arquivo pops
    hp.status = '1';
    if (write_header_pops(&hp, fptr_pops) >= ERROR){
        exit_14(fptr_pops, fptr_index, begin, filters, updates, n_updates, 100);
    }

    free_list(begin);
    free_filters(filters, n_updates); 
    free_filters(updates, n_updates);
    fclose(fptr_pops);
    fclose(fptr_index);

    BinarioNaTela(filename_pops);
    BinarioNaTela(filename_index);
}


// Atualiza um registro em disco e na lista de indices
int update_regpops(RegPoPs* old_rp, HeaderPoPs* hp, FILE* fptr_pops, Filter* update, Node* begin, long int offset){
    if (fptr_pops == NULL)
        return return_error(POPS_FILE_ERROR, "update_regpops", 1);

    RegPoPs new_rp = *old_rp;
    build_reg_pops_from_update(update, &new_rp);

    // Registro atualizado é grande demais para o espaço velho
    if (new_rp.regSize > old_rp->regSize){
        if (remove_from_pops(old_rp, offset, hp, fptr_pops) >= ERROR)
            return return_error(ERROR, "update_regpops", 2);

        offset = insert_in_pops(&new_rp, hp, fptr_pops);

        if (offset >= ERROR)
            return return_error(ERROR, "update_regpops", 3);
    }

    // Registro atualizado cabe no espaço velho
    else{
        new_rp.regSize = old_rp->regSize;

        fseek(fptr_pops, offset, SEEK_SET);
        if (write_reg_pops_as_removed(old_rp, fptr_pops) >= ERROR)
            return return_error(ERROR, "update_regpops", 4);

        fseek(fptr_pops, offset, SEEK_SET);
        if (write_reg_pops(&new_rp, fptr_pops) >= ERROR)
            return return_error(ERROR, "update_regpops", 5);
    }

    if (offset < 0) offset*=-1; 

    remove_from_list(&begin, old_rp->idPoPs);
    insert_in_list(&begin, new_rp.idPoPs, offset);

    return OK;
}


// Rotina de saida antecipada da func14
void exit_14(FILE* fptr_pops, FILE* fptr_index, Node* begin, Filter* filters, Filter* updates, int n_updates, int error_place){
    if (begin != NULL) free_list(begin);
    if (filters != NULL) free_filters(filters, n_updates); 
    if (updates != NULL) free_filters(updates, n_updates);
    exit_with_error(fptr_pops, fptr_index, error_place);
}
