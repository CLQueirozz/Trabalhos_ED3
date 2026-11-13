//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "func10.h"


// SELECT * FROM PoPs
void func10(){

    // Lê o nome do arquivo arquivoEntrada.bin do comando
    char* token = strtok(NULL, " \n\r");  // Nome do arquivo pops
    char filename_data_bin[30];
    strcpy(filename_data_bin, token);

    // Abre o arquivo pops e lê o header
    FILE* fptr_pops = NULL;
    HeaderPoPs hp;
    if (initialize_pops_file(&fptr_pops, filename_data_bin, &hp, "rb") >= ERROR)
        exit_with_error(fptr_pops, NULL, 10);
    
    RegPoPs rp;
    int found_record = 0;

    // Itera sobre os registros do arquivo
    for (int j = 0; j < hp.num_pops + hp.removed_count; j++){
        int read_reg_result = read_reg_pops(&rp, fptr_pops);

        if (read_reg_result >= ERROR)
            exit_with_error(fptr_pops, NULL, 20);
        
        // Ignora registros deletados
        if (read_reg_result == OK_EMPTY) 
            continue;

        print_reg_pops(&rp);
        found_record = 1;
    }

    if (found_record == 0) 
        printf("%s", NO_RECORDS);

    fclose(fptr_pops);
}

