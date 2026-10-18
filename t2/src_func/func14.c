//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "func14.h"


// UPDATE table SET (...) WHERE (...)
void func14(){

    // Separa o comando em arquivoEntrada.bin, arquivoIndicePrimario.bin e n
    char* token = strtok(NULL, " ");    // Nome do arquivo pops
    char filename_pops[30];
    strcpy(filename_pops, token);

    token = strtok(NULL, " ");          // Nome do arquivo index
    char filename_index[30];
    strcpy(filename_index, token);

    token = strtok(NULL, " \n\r");      // Quantos updates são
    int n_updates = atoi(token);

    // Abre os arquivos e lê o headers
    FILE* fptr_pops = fopen(filename_pops, "rb+");
    if (fptr_pops == NULL) 
        exit_with_error(NULL, NULL);

    HeaderPoPs header_pops;
    if (read_header_pops(&header_pops, fptr_pops) >= ERROR)
        exit_with_error(fptr_pops, NULL);

    FILE* fptr_index = fopen(filename_index, "rb+");
    if (fptr_index == NULL) 
        exit_with_error(fptr_pops, NULL);

    HeaderIndex header_index;
    if (read_header_index(&header_index, fptr_index) >= ERROR)
        exit_with_error(fptr_pops, fptr_index);

    // ...

    fclose(fptr_pops);
    fclose(fptr_index);

    BinarioNaTela(filename_pops);
    BinarioNaTela(filename_index);
}
