//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "func4.h"

// SELECT * FROM table WHERE RRN = ...
void func4(){

     // Separa o comando em arquivoEntrada.bin e RRN
    char* token = strtok(NULL, " ");  // Nome do arquivo
    char filename_bin[30];
    strcpy(filename_bin, token);

    token = strtok(NULL, "\n\r");  // Qual o RRN do registro que deseja buscar
    int rrn = atoi(token);

    // Abre o arquivo e lê o header
    FILE* fptr = fopen(filename_bin, "rb");

    if (fptr == NULL) 
        exit_with_error(fptr);

    Header header;
    if (read_header(&header, fptr) >= ERROR)
        exit_with_error(fptr);

    if (rrn >= header.next){    // RRN inexistente
        printf("%s", NO_RECORDS);
        fclose(fptr);
        return;
    }

    int jump = HEADER_SIZE + rrn*REG_SIZE;
    fseek(fptr, jump, SEEK_SET);  // Pula para o RRN desejado

    Reg reg;
    int reg_result = read_reg(&reg, 1, fptr);

    if (reg_result >= ERROR)
        exit_with_error(fptr);
    
    fclose(fptr);

    if (reg_result == OK_EMPTY){    // RRN deletado
        printf("%s", NO_RECORDS);
        return;
    }

    print_reg(&reg);   
}

