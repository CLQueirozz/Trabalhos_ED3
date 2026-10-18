//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "func8.h"


// CREATE TABLE
void func8(){

    // Separa o comando em arquivoEntrada.csv arquivoSaida.bin
    char* token;
    
    token = strtok(NULL, " ");  // Nome do arquivo csv
    char filename_csv[30];
    strcpy(filename_csv, token);

    token = strtok(NULL, " \n\r");  // Nome do arquivo bin
    char filename_bin[30];
    strcpy(filename_bin, token);

    // Abre os arquivos csv e bin
    FILE* fptr_csv = fopen(filename_csv, "r");
    if (fptr_csv == NULL) 
        exit_with_error(NULL, NULL);
    
    FILE* fptr_bin = fopen(filename_bin, "wb");
    if (fptr_bin == NULL) 
        exit_with_error(fptr_csv, NULL);
    
    // ...

    fclose(fptr_csv);
    fclose(fptr_bin);

    BinarioNaTela(filename_bin);
}
