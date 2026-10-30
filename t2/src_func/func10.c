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
        exit_with_error(NULL, NULL, 1);

    HeaderPoPs hp;
    if (read_header_pops(&hp, fptr_pops) >= ERROR)
        exit_with_error(fptr_pops, NULL, 2);
    
    RegPoPs rp;
    int found_record;

    // Itera sobre os registros do arquivo
    for (int j = 0; j < hp.num_pops + hp.removed_count; j++){
        int reg_result = read_reg_pops(&rp, fptr_pops);

        if (reg_result >= ERROR)
            exit_with_error(fptr_pops, NULL, 3);
        
        if (reg_result == OK_EMPTY) continue; // Ignora registros deletado

        print_reg_pops(&rp);
        found_record = 1;
    }

    if (found_record == 0) 
        printf("%s", NO_RECORDS);

    fclose(fptr_pops);
}

