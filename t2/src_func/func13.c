//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "func13.h"


// INSERT INTO table (...)
void func13(){

    // Separa o comando em arquivoEntrada.bin, arquivoIndicePrimario.bin e n
    char* token = strtok(NULL, " ");
    char filename_pops[30];
    strcpy(filename_pops, token);

    token = strtok(NULL, " ");
    char filename_index[30];
    strcpy(filename_index, token);

    token = strtok(NULL, " \n\r");
    int n_inserts = atoi(token);

    // Abre os arquivos, lê o headers, marca-os como inconsistente
    FILE* fptr_pops = NULL;
    HeaderPoPs hp;
    FILE* fptr_index = NULL;
    HeaderIndex hi;
    
    if (initialize_pops_file(&fptr_pops, filename_pops, &hp, "rb+") >= ERROR)
        exit_13(fptr_pops, fptr_index, NULL, 10);

    if (initialize_index_file(&fptr_index, filename_index, &hi, "rb+") >= ERROR)
        exit_13(fptr_pops, fptr_index, NULL, 20);

    // Constrói a lista encadeada de indices a partir do arquivo PoPs
    Node* begin = NULL;
    if (create_list(&begin, &hp, fptr_pops) >= ERROR)
        exit_13(fptr_pops, fptr_index, begin, 30);

    RegPoPs rp;
    long int offset;

    // Itera sobre cada um dos inserts
    for (int i = 0; i < n_inserts; i++){
        if (build_reg_pops_from_stdin(&rp) >= ERROR)
            exit_13(fptr_pops, fptr_index, begin, 40);

        offset = insert_in_pops(&rp, &hp, fptr_pops);

        if (offset >= ERROR)
            exit_13(fptr_pops, fptr_index, begin, 50);

        if (insert_in_list(&begin, rp.idPoPs, -1*offset) >= ERROR)
            exit_13(fptr_pops, fptr_index, begin, 60);
    }

    // Reescreve o arquivo de indices atualizado
    if (save_list(begin, &hi, filename_index, fptr_index) >= ERROR)
        exit_13(fptr_pops, fptr_index, begin, 70);

    // Atualiza o cabeçalho do arquivo pops
    hp.status = '1';
    if (write_header_pops(&hp, fptr_pops) >= ERROR)
        exit_13(fptr_pops, fptr_index, begin, 80);

    free_list(begin);

    fclose(fptr_pops);
    fclose(fptr_index);

    BinarioNaTela(filename_pops);
    BinarioNaTela(filename_index);
    
}


// Rotina de saida antecipada da func13
void exit_13(FILE* fptr_pops, FILE* fptr_index, Node* begin, int error_place){
    if (begin != NULL) free_list(begin);
    exit_with_error(fptr_pops, fptr_index, error_place);
}