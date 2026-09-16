//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "func1.h"


// CREATE TABLE
void func1(){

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
        exit_with_error(fptr_csv);
    
    FILE* fptr_bin = fopen(filename_bin, "wb");
    if (fptr_bin == NULL) 
        exit_with_error(fptr_csv);
    
    // Já escreve o Header no arquivo binário como inconsistente
    Header header = create_header('0');
    if (write_header(&header, fptr_bin) >= ERROR){
        fclose(fptr_csv); exit_with_error(fptr_bin);
    }

    // Lê o csv
    char buffer[80];
    Reg reg;
    reg.rem = '0';
    reg.stack = NULL_INT;
    fgets(buffer, 78, fptr_csv);    // Linha de cabeçalho do csv

    while (fgets(buffer, 78, fptr_csv) != NULL){
        // Converte a linha do csv em um registro
        if (build_reg_from_csv(buffer, &reg) >= ERROR){
            fclose(fptr_csv); exit_with_error(fptr_bin);
        }

        // Escreve o registro em disco
        if (write_reg(&reg, fptr_bin) >= ERROR) {
            fclose(fptr_csv); exit_with_error(fptr_bin);
        }
        
        header.next++;  // Atualiza o proximo RRN disponivel
    }

    header.status = '1';
    header.pair_count = header.next;
    write_header(&header, fptr_bin);    // Atualiza o cabecalho

    fclose(fptr_csv);
    fclose(fptr_bin);

    BinarioNaTela(filename_bin);
}
