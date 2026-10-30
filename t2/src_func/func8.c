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
        exit_with_error(NULL, NULL, 10);
    
    FILE* fptr_pops = fopen(filename_bin, "wb");
    if (fptr_pops == NULL) 
        exit_with_error(fptr_csv, NULL, 20);
    
    HeaderPoPs hp = create_header_pops('0');
    if (write_header_pops(&hp, fptr_pops) >= ERROR){
        exit_with_error(fptr_pops, fptr_csv, 30);
    }

    char buffer[80];
    RegPoPs rp;
    rp.rem = '0';
    rp.stack = NULL_INT;
    fgets(buffer, 78, fptr_csv);    // Linha de cabeçalho do csv

    while (fgets(buffer, 78, fptr_csv) != NULL){

        // Converte a linha do csv em um registro
        if (build_reg_pops_from_csv(buffer, &rp) >= ERROR)
            exit_with_error(fptr_pops, fptr_csv, 40);
        
        // Escreve o registro em disco
        if (write_reg_pops(&rp, fptr_pops) >= ERROR) 
            exit_with_error(fptr_pops, fptr_csv, 50);
        
        // Atualiza constantes do header
        hp.next+=rp.regSize;
        hp.num_pops++;
    }

    // Atualiza o cabecalho do arquivo pops
    hp.status = '1';
    write_header_pops(&hp, fptr_pops);

    fclose(fptr_csv);
    fclose(fptr_pops);

    BinarioNaTela(filename_bin);
}
