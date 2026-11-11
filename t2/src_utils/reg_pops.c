//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "reg_pops.h"


// Escreve registro do arquivo pops em disco 
int write_reg_pops(const RegPoPs* reg_pops, FILE* fptr_pops){

    if (fptr_pops == NULL)
        return return_error(POPS_FILE_ERROR, "write_reg_pops", 1);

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


// Escreve metadados do registro (removido, tamanho_reg, pilha_RRN) mais o lixo ('$') no arquivo pops em disco
int write_reg_pops_as_removed(const RegPoPs* reg_pops, FILE* fptr_pops){

    if (fptr_pops == NULL){
        return return_error(POPS_FILE_ERROR, "write_reg_pops_as_removed", 1);
    }

    fwrite(&(reg_pops->rem), CHAR_SIZE, 1, fptr_pops);
    fwrite(&(reg_pops->regSize), INT_SIZE, 1, fptr_pops);
    fwrite(&(reg_pops->stack), LONG_INT_SIZE, 1, fptr_pops);

    // Preenche o lixo com $
    size_t trash_size = (size_t)((reg_pops->regSize) - (INT_SIZE + CHAR_SIZE + LONG_INT_SIZE));

    for (size_t i = 0; i < trash_size; i++) {
        if (fwrite(&NULL_CHAR, CHAR_SIZE, 1, fptr_pops) != 1)
            return return_error(ERROR, "write_reg_pops_as_removed", 2);
    }
    
    return OK;
}


// Lê registro do arquivo pops do disco
int read_reg_pops(RegPoPs* reg_pops, FILE* fptr_pops){

    if (fptr_pops == NULL)
        return return_error(POPS_FILE_ERROR, "read_reg_pops", 1);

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

    if (rest_of_reg_pops_len < 0) {
        return return_error(ERROR, "read_reg_pops", 2);
    }

    if (rest_of_reg_pops_len >= (int)sizeof(buffer)) {
        return return_error(ERROR, "read_reg_pops", 3);
    }
    
    size_t bytes_lidos = fread(buffer, 1, rest_of_reg_pops_len, fptr_pops);
    
    if (bytes_lidos != (size_t)rest_of_reg_pops_len) {
        return return_error(ERROR, "read_reg_pops", 4);
    }
    
    buffer[bytes_lidos] = '\0';

    char delimitador[2] = {SEP, '\0'};
    char* ptr = buffer;
    char* token;

    token = strsep(&ptr, delimitador);
    strcpy(reg_pops->namePoPs, token);

    token = strsep(&ptr, delimitador);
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
    else return return_error(ERROR, "build_reg_pops_from_csv", 0);

    // Lê o nomePoPs
    token = strsep(&ptr, ",");
    if (token != NULL) {
        strcpy(reg_pops->namePoPs, token); 
        reg_size += strlen(token);
    } 
    else return return_error(ERROR, "build_reg_pops_from_csv", 1);

    // Lê o nomePais
    token = strsep(&ptr, ",");
    if (token != NULL) {
        strcpy(reg_pops->nameCountry, token); 
        reg_size += strlen(token);
    } 
    else return return_error(ERROR, "build_reg_pops_from_csv", 2);

    // Lê o siglaPais
    token = strsep(&ptr, " \r\n");
    if (token != NULL) {
        if (*token == '\0') {strcpy(reg_pops->countryAbv, NULL_COUNTRYABV);}
        else strcpy(reg_pops->countryAbv, token);
    } 
    else return return_error(ERROR, "build_reg_pops_from_csv", 3);

    reg_pops->regSize = reg_size;

    return OK;
}


// Constroi um struct Reg a partir de uma entrada do usuário
RegPoPs build_reg_pops_from_stdin(char* buffer){
    RegPoPs reg_pops;
    reg_pops.rem = '0';
    reg_pops.stack = NULL_INT;

    buffer[strcspn(buffer, "\n")] = '\0';

    char idPoPs[8];
    size_t str_size = strcspn(buffer, " ");
    strncpy(idPoPs, buffer, str_size);
    idPoPs[str_size] = '\0';

    if (strcmp(idPoPs, NULO_str) == 0) 
        reg_pops.idPoPs = NULL_INT;
    else 
        reg_pops.idPoPs = atoi(idPoPs);

    buffer += (str_size + 1);

    if (buffer[0] == 'N' || buffer[0] == 'n') {
        reg_pops.namePoPs[0] = '\0'; 
        str_size = 4;
    } 

    else {
        buffer++;
        str_size = strcspn(buffer, DOUBLE_QUOTE);
        strncpy(reg_pops.namePoPs, buffer, str_size);
        reg_pops.namePoPs[str_size] = '\0';
        buffer++;
    }

    buffer += (str_size + 1);

    if (buffer[0] == 'N' || buffer[0] == 'n') {
        reg_pops.nameCountry[0] = '\0'; 
        str_size = 4;
    } 

    else {
        buffer++;
        str_size = strcspn(buffer, DOUBLE_QUOTE);
        strncpy(reg_pops.nameCountry, buffer, str_size);
        reg_pops.nameCountry[str_size] = '\0';
        buffer++;
    }

    buffer += (str_size + 1);

    if (buffer[0] == 'N' || buffer[0] == 'n' || buffer[0] == '\0') {
        strcpy(reg_pops.countryAbv, NULL_COUNTRYABV);
    } 

    else {
        buffer++;
        strncpy(reg_pops.countryAbv, buffer, 2);
        reg_pops.countryAbv[2] = '\0';
    }

    reg_pops.regSize = SMALLEST_REG_SIZE_POPS + strlen(reg_pops.namePoPs) + strlen(reg_pops.nameCountry);

    return reg_pops;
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

}


