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
    
    FILE* fptr_pops = fopen(filename_bin, "wb");
    if (fptr_pops == NULL) 
        exit_with_error(fptr_csv, NULL);
    
    HeaderPoPs headerpops = create_header_pops('0');
    if (write_header_pops(&headerpops, fptr_pops) >= ERROR){
        exit_with_error(fptr_pops, fptr_csv);
    }

    char buffer[80];
    RegPops regpops;
    regpops.rem = '0';
    regpops.stack = NULL_INT;
    fgets(buffer, 78, fptr_csv);    // Linha de cabeçalho do csv
    while (fgets(buffer, 78, fptr_csv) != NULL){
        // Converte a linha do csv em um registro
        if (build_reg_pops_from_csv(buffer, &regpops) >= ERROR){
            exit_with_error(fptr_pops, fptr_csv);
        }

        // Escreve o registro em disco
        if (write_reg_pops(&regpops, fptr_pops) >= ERROR) {
            exit_with_error(fptr_pops, fptr_csv);
        }
        
        headerpops.next+=regpops.regSize;
        headerpops.num_pops++;  // Atualiza o proximo RRN disponivel
    }

    headerpops.status = '1';
    write_header_pops(&headerpops, fptr_pops);    // Atualiza o cabecalho



    fclose(fptr_csv);
    fclose(fptr_pops);

    BinarioNaTela(filename_bin);
}
