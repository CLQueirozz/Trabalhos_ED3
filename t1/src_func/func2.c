//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "func2.h"

// SELECT * FROM table
void func2(){

    // Lê o nome do arquivo arquivoEntrada.bin do comando

    char* token = strtok(NULL, " \n\r");  // Nome do arquivo
    char filename_bin[30];
    strcpy(filename_bin, token);

    // Abre o arquivo e lê o header
    FILE* fptr = fopen(filename_bin, "rb");
    if (fptr == NULL) 
        exit_with_error(fptr);

    Header header;
    if (read_header(&header, fptr) >= ERROR)
        exit_with_error(fptr);
    
    // Percorre o arquivo e lê os registros
    Reg reg;
    int found_record = 0;

    for (int j = 0; j < header.next; j++){  // Itera sobre os registros do arquivo
        int reg_result = read_reg(&reg, 1, fptr);

        if (reg_result >= ERROR)
            exit_with_error(fptr);
        
        if (reg_result == OK_EMPTY) continue; // Ignora registros deletados

        print_reg(&reg);
        found_record = 1;
    }

    if (found_record == 0) 
        printf("%s", NO_RECORDS);

    fclose(fptr);
}