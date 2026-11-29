//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "regt1.h"


// Escreve registro em disco 
// Obs: fptr tem que estar já apontando para o início do registro, e irá voltar apontando para o primeiro byte do próximo registro!!!
int write_reg(const Reg* reg, FILE* fptr){

    if (fptr == NULL)
        return return_error(FILE_ERROR, "write_reg", 1);


    fwrite(&(reg->rem), CHAR_SIZE, 1, fptr);
    fwrite(&(reg->stack), INT_SIZE, 1, fptr);
    fwrite(&(reg->idPoPs), INT_SIZE, 1, fptr);
    fwrite(&(reg->idPopsConn), INT_SIZE, 1, fptr);
    fwrite(&(reg->speed), INT_SIZE, 1, fptr);
    fwrite(&(reg->unit), CHAR_SIZE, 1, fptr);

    return OK;
}


// Escreve metadados do registro (removido, pilha_RRN) mais o lixo ('$') em disco 
// Obs: fptr tem que estar já apontando para o início do registro, e irá voltar apontando para o primeiro byte do próximo registro!!!
int write_reg_as_removed(const Reg* reg, FILE* fptr){

    if (fptr == NULL)
    return return_error(FILE_ERROR, "write_reg_as_removed", 1);

    fwrite(&(reg->rem), CHAR_SIZE, 1, fptr);
    fwrite(&(reg->stack), INT_SIZE, 1, fptr);

    // preenche o lixo com $ e pula o resto do registro
    int trash_size = 3*INT_SIZE + CHAR_SIZE;
    char trash_char ='$';

    for(int i = 0; i < trash_size; i++){
        fwrite(&trash_char, CHAR_SIZE, 1, fptr);
    }
    
    fseek(fptr, trash_size, SEEK_CUR);  // Pula o resto do registro


    return OK;
}


// Lê registro do disco
// Obs: fptr tem que estar já apontando para o início do registro, e irá voltar apontando para o primeiro byte do próximo registro!!!
int read_reg(Reg* reg, int ignore_rem, FILE* fptr){

    if (fptr == NULL)
        return return_error(FILE_ERROR, "read_reg", 1);

    fread(&(reg->rem), 1, 1, fptr);

    // Se é para ignorar os removidos, retorna com flag de vazio
    if (ignore_rem == 1 && reg->rem == '1'){
        int jump = 4*INT_SIZE + CHAR_SIZE;
        fseek(fptr, jump, SEEK_CUR);    // Pula para o primeiro byte do próximo registro
        return OK_EMPTY;
    }

    fread(&(reg->stack), INT_SIZE, 1, fptr);
    fread(&(reg->idPoPs), INT_SIZE, 1, fptr);
    fread(&(reg->idPopsConn), INT_SIZE, 1, fptr);
    fread(&(reg->speed), INT_SIZE, 1, fptr);
    fread(&(reg->unit), CHAR_SIZE, 1, fptr);

    return OK;
}


// Constroi um struct Reg a partir de uma linha de csv
int build_reg_from_csv(char* buffer, Reg* reg){
    char* ptr = buffer;

    // Lê o idPoPs
    char* token = strsep(&ptr, ",");
    if (token != NULL) {
        if (*token == '\0') reg->idPoPs = NULL_INT;
        else reg->idPoPs = atoi(token);
    } 
    else return return_error(ERROR, "build_reg_from_csv", 0);

    // Lê o idPoPsConn
    token = strsep(&ptr, ",");
    if (token != NULL) {
        if (*token == '\0') reg->idPopsConn = NULL_INT;
        else reg->idPopsConn = atoi(token);
    } 
    else return return_error(ERROR, "build_reg_from_csv", 1);

    // Lê a velocidade
    token = strsep(&ptr, ",");
    if (token != NULL) {
        if (*token == '\0') reg->speed = NULL_INT;
        else reg->speed = atoi(token);
    } 
    else return return_error(ERROR, "build_reg_from_csv", 2);

    // Lê a unidadeMedida
    token = strsep(&ptr, "\n\r");
    if (token != NULL) {
        if (*token == '\0') reg->unit = NULL_CHAR;
        else reg->unit = token[0];
    } 
    else return return_error(ERROR, "build_reg_from_csv", 3);

    return OK;
}


// Constroi um struct Reg a partir de uma entrada do usuário
Reg build_reg_from_stdin(char* buffer){
    Reg reg;
    reg.rem = '0';
    reg.stack = NULL_INT;

    char* idPoPs = strtok(buffer, " ");
    if (idPoPs == NULL || strcmp(idPoPs, NULO_str) == 0) reg.idPoPs = NULL_INT;
    else reg.idPoPs = atoi(idPoPs);
    
    char* idPopsConn = strtok(NULL, " ");
    if (idPopsConn == NULL || strcmp(idPopsConn, NULO_str) == 0) reg.idPopsConn = NULL_INT;
    else reg.idPopsConn = atoi(idPopsConn);

    char* speed = strtok(NULL, " ");
    if (speed == NULL || strcmp(speed, NULO_str) == 0) reg.speed = NULL_INT;
    else reg.speed = atoi(speed);

    char* unit = strtok(NULL, "\r\n");
    if (unit == NULL || strcmp(unit, NULO_str) == 0) reg.unit = '$'; 
    else reg.unit = unit[1];

    return reg;
}


// Printa o registro para tela
void print_reg(const Reg* reg){

    if (reg->idPoPs == NULL_INT) printf("%s ", NULO_str);
    else printf("%d ", reg->idPoPs);

    if (reg->idPopsConn == NULL_INT) printf("%s ", NULO_str);
    else printf("%d ", reg->idPopsConn);

    if (reg->speed == NULL_INT) printf("%s ", NULO_str);
    else printf("%d ", reg->speed);

    if (reg->unit == NULL_CHAR) printf("%s ", NULO_str);
    else printf("\"%c\"\n", reg->unit);

}