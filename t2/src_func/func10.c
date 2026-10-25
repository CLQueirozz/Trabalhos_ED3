//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "func10.h"


// SELECT * FROM table
void func10(){

    // Lê o nome do arquivo arquivoEntrada.bin do comando
    char* token = strtok(NULL, " \n\r");  // Nome do arquivo pops
    char filename_data_bin[30];
    strcpy(filename_data_bin, token);

    // Abre o arquivo pops e lê o header
    FILE* fptr_pops = fopen(filename_data_bin, "rb");
    if (fptr_pops == NULL) 
        exit_with_error(NULL, NULL);

    HeaderPoPs header_pops;
    if (read_header_pops(&header_pops, fptr_pops) >= ERROR)
        exit_with_error(NULL, NULL);
    
    RegPops Reg;
    int found_record;

    for (int j = 0; j < header_pops.num_pops; j++){  // Itera sobre os registros do arquivo
        int reg_result = read_reg_pops(&Reg, fptr_pops);

        if (reg_result >= ERROR)
            exit_with_error(fptr_pops, NULL);
        
        if (reg_result == OK_EMPTY) continue; // Ignora registros deletados

        print_reg_pops(&Reg);
        found_record = 1;
    }

    if (found_record == 0) 
        printf("%s", NO_RECORDS);

    fclose(fptr_pops);
}
