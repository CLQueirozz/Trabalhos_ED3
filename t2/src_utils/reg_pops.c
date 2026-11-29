//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "reg_popst2.h"


// Escreve registro do arquivo pops em disco 
// O fptr_pops tem que vir apontando para o primeiro byte do registro que será escrito no arquivo pops
// O fptr_pops volta apontando para o primeiro byte do sucessor do registro que foi escrito no arquivo pops
int write_reg_pops(const RegPoPs* reg_pops, FILE* fptr_pops){

    if (fptr_pops == NULL)
        return return_with_error(POPS_FILE_ERROR, "write_reg_pops", 1);

    fwrite(&(reg_pops->rem), CHAR_SIZE, 1, fptr_pops);
    fwrite(&(reg_pops->regSize), INT_SIZE, 1, fptr_pops);
    fwrite(&(reg_pops->stack), LONG_INT_SIZE, 1, fptr_pops);
    fwrite(&(reg_pops->idPoPs), INT_SIZE, 1, fptr_pops);
    fwrite(&(reg_pops->countryAbv), 2*CHAR_SIZE, 1, fptr_pops);
    fwrite(&(reg_pops->namePoPs), (strlen(reg_pops->namePoPs))*CHAR_SIZE, 1, fptr_pops);
    fwrite(&SEP, CHAR_SIZE, 1, fptr_pops);
    fwrite(&(reg_pops->nameCountry), (strlen(reg_pops->nameCountry))*CHAR_SIZE, 1, fptr_pops);
    fwrite(&SEP, CHAR_SIZE, 1, fptr_pops);

    return OK;
}


// Escreve metadados do registro (removido, tamanho_reg, pilha_offset) mais o lixo ('$') no arquivo pops
// O fptr_pops tem que vir apontando para o primeiro byte do registro que será escrito como removido no arquivo pops
// O fptr_pops volta apontando para o primeiro byte do sucessor do registro que foi escrito como removido no arquivo pops
int write_reg_pops_as_removed(const RegPoPs* reg_pops, FILE* fptr_pops){

    if (fptr_pops == NULL){
        return return_with_error(POPS_FILE_ERROR, "write_reg_pops_as_removed", 1);
    }

    fwrite(&(reg_pops->rem), CHAR_SIZE, 1, fptr_pops);
    fwrite(&(reg_pops->regSize), INT_SIZE, 1, fptr_pops);
    fwrite(&(reg_pops->stack), LONG_INT_SIZE, 1, fptr_pops);

    // Preenche o lixo com $
    size_t trash_size = (size_t)((reg_pops->regSize) - (INT_SIZE + CHAR_SIZE + LONG_INT_SIZE));

    for (size_t i = 0; i < trash_size; i++) {
        if (fwrite(&NULL_CHAR, CHAR_SIZE, 1, fptr_pops) != 1)
            return return_with_error(ERROR, "write_reg_pops_as_removed", 2);
    }
    
    return OK;
}


// Lê registro do arquivo pops do disco
// O fptr_pops tem que vir apontando para o primeiro byte do registro que será lido do arquivo pops
// O fptr_pops volta apontando para o primeiro byte do sucessor do registro que foi lido do arquivo pops
int read_reg_pops(RegPoPs* reg_pops, FILE* fptr_pops){

    if (fptr_pops == NULL)
        return return_with_error(POPS_FILE_ERROR, "read_reg_pops", 1);

    fread(&(reg_pops->rem), CHAR_SIZE, 1, fptr_pops);
    fread(&(reg_pops->regSize), INT_SIZE, 1, fptr_pops);
    fread(&(reg_pops->stack), LONG_INT_SIZE, 1, fptr_pops);

    // Se está removido retorna com flag de vazio
    if (reg_pops->rem == '1'){
        int jump = reg_pops->regSize - (INT_SIZE + CHAR_SIZE + LONG_INT_SIZE);
        fseek(fptr_pops, jump, SEEK_CUR);    // Pula para o primeiro byte do próximo registro
        return OK_EMPTY;
    }

    fread(&(reg_pops->idPoPs), INT_SIZE, 1, fptr_pops);
    fread(&(reg_pops->countryAbv), 2*CHAR_SIZE, 1, fptr_pops);

    int rest_of_reg_pops_len = reg_pops->regSize - (2*INT_SIZE + LONG_INT_SIZE+ 3*CHAR_SIZE);
    char buffer[150];

    if ((rest_of_reg_pops_len < 0) || (rest_of_reg_pops_len >= (int)sizeof(buffer)))
        return return_with_error(ERROR, "read_reg_pops", 2);
    
    size_t bytes_read = fread(buffer, 1, rest_of_reg_pops_len, fptr_pops);
    
    if (bytes_read != (size_t)rest_of_reg_pops_len) {
        return return_with_error(ERROR, "read_reg_pops", 3);
    }
    
    buffer[bytes_read] = '\0';

    char delimiter[2] = {SEP, '\0'};
    char* ptr = buffer;
    char* token;

    token = strsep(&ptr, delimiter);
    strcpy(reg_pops->namePoPs, token);

    token = strsep(&ptr, delimiter);
    strcpy(reg_pops->nameCountry, token);

    return OK;
}


// Constroi um struct Reg a partir de uma linha de csv
int build_reg_pops_from_csv(char* buffer, RegPoPs* reg_pops){

    int reg_size = SMALLEST_REG_SIZE_POPS;

    char* ptr = buffer;
    char* token = strsep(&ptr, ","); // Pula o contador

    // Lê o idPoPs
    token = strsep(&ptr, ",");
    if (token != NULL) {
        if (*token == '\0') reg_pops->idPoPs = NULL_INT;
        else reg_pops->idPoPs = atoi(token);
    } 
    else return return_with_error(ERROR, "build_reg_pops_from_csv", 1);

    // Lê o nomePoPs
    token = strsep(&ptr, ",");
    if (token != NULL) {
        strcpy(reg_pops->namePoPs, token); 
        reg_size += strlen(token);
    } 
    else return return_with_error(ERROR, "build_reg_pops_from_csv", 2);

    // Lê o nomePais
    token = strsep(&ptr, ",");
    if (token != NULL) {
        strcpy(reg_pops->nameCountry, token); 
        reg_size += strlen(token);
    } 
    else return return_with_error(ERROR, "build_reg_pops_from_csv", 3);

    // Lê o siglaPais
    token = strsep(&ptr, " \r\n");
    if (token != NULL) {
        if (*token == '\0') {strcpy(reg_pops->countryAbv, NULL_COUNTRYABV);}
        else strcpy(reg_pops->countryAbv, token);
    } 
    else return return_with_error(ERROR, "build_reg_pops_from_csv", 4);

    reg_pops->regSize = reg_size;

    return OK;
}


// Constroi um struct Reg a partir de uma entrada do usuário
int build_reg_pops_from_stdin(RegPoPs* rp){

    char line[200];
    if (fgets(line, 198, stdin) == NULL)
        return return_with_error(ERROR, "build_reg_pops_from_stdin", 1);

    rp->rem = '0';
    rp->stack = NULL_INT;

    // Lê o idPoPs
    char value[50]; 
    scan_quote_string(line, value);
    if (value[0] == '\0') rp->idPoPs = NULL_INT;
    else rp->idPoPs = atoi(value);
        
    // Lê o namePoPs
    scan_quote_string(NULL, value);
    strcpy(rp->namePoPs, value);

    // Lê o nameCountry
    scan_quote_string(NULL, value);
    strcpy(rp->nameCountry, value);

    // Lê o countryAbv
    scan_quote_string(NULL, value);
    if (value[0] == '\0') strcpy(rp->countryAbv, NULL_COUNTRYABV);
    else strcpy(rp->countryAbv, value);

    rp->regSize = SMALLEST_REG_SIZE_POPS + strlen(rp->namePoPs) + strlen(rp->nameCountry);

    return OK;
}


// Printa o registro pops para tela
void print_reg_pops(const RegPoPs* reg_pops){

    if (reg_pops->idPoPs == NULL_INT) printf("%s ", NULO_str);
    else printf("%d ", reg_pops->idPoPs);

    if (reg_pops->namePoPs[0] == '\0') printf("%s ", NULO_str);
    else printf("%s ", reg_pops->namePoPs);

    if (reg_pops->nameCountry[0] == '\0') printf("%s ", NULO_str);
    else printf("%s ", reg_pops->nameCountry);

    if (reg_pops->countryAbv[0] == NULL_CHAR) printf("%s\n", NULO_str);
    else printf("%s\n", reg_pops->countryAbv);

    return;
}


