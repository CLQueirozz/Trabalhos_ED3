//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "func9.h"


// CREATE INDEX idxPopS ON PoPs (idPoPs ASC)
void func9(){

    // Separa o comando em arquivoEntrada.bin e arquivoIndicePrimario.bin
    char* token = strtok(NULL, " ");  // Nome do arquivo pops
    char filename_pops[30];
    strcpy(filename_pops, token);

    token = strtok(NULL, " \n\r");  // Nome do arquivo index
    char filename_index[30];
    strcpy(filename_index, token);

    // Abre os arquivos, lê os headers, troca a consistência do arquivo de index
    FILE* fptr_pops = NULL;
    HeaderPoPs hp;
    FILE* fptr_index = NULL;
    HeaderIndex hi;

    if (initialize_pops_file(&fptr_pops, filename_pops, &hp, "rb") >= ERROR)
        exit_with_error(fptr_pops, fptr_index, 10);

    if (initialize_index_file(&fptr_index, filename_index, &hi, "wb") >= ERROR)
        exit_with_error(fptr_pops, fptr_index, 20);

    // Constrói a lista encadeada de indices a partir do arquivo PoPs
    Node* begin = NULL;
    if (create_list(&begin, &hp, fptr_pops) >= ERROR){
        free_list(begin);
        exit_with_error(fptr_pops, fptr_index, 30);
    }

    // Salva a lista encadeada de indices no arquivo de indices
    if (save_list(begin, &hi, filename_index, fptr_index) >= ERROR){
        free_list(begin);
        exit_with_error(fptr_pops, fptr_index, 40);
    }
        
    free_list(begin);
    fclose(fptr_pops);
    fclose(fptr_index);

    BinarioNaTela(filename_index);
}

