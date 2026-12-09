//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "reg_conn.h"


// Escreve registro do arquivo conn em disco 
// O fptr_conn tem que vir apontando para o primeiro byte do registro que será escrito no arquivo conn
// O fptr_conn volta apontando para o primeiro byte do sucessor do registro que foi escrito no arquivo conn
int write_reg_conn(const RegConn* rc, FILE* fptr_conn){

    if (fptr_conn == NULL)
        return return_with_error(CONN_FILE_ERROR, "write_reg_conn", 1);

    fwrite(&(rc->rem), CHAR_SIZE, 1, fptr_conn);
    fwrite(&(rc->stack), INT_SIZE, 1, fptr_conn);
    fwrite(&(rc->idpops), INT_SIZE, 1, fptr_conn);
    fwrite(&(rc->idpops_conn), INT_SIZE, 1, fptr_conn);
    fwrite(&(rc->speed), INT_SIZE, 1, fptr_conn);
    fwrite(&(rc->unit), CHAR_SIZE, 1, fptr_conn);

    return OK;
}


// Lê registro do arquivo conn do disco
// O fptr_conn tem que vir apontando para o primeiro byte do registro que será lido do arquivo conn
// O fptr_conn volta apontando para o primeiro byte do sucessor do registro que foi lido do arquivo conn
int read_reg_conn(RegConn* rc, FILE* fptr_conn){

    if (fptr_conn == NULL)
        return return_with_error(CONN_FILE_ERROR, "read_reg_conn", 1);

    size_t count = fread(&(rc->rem), 1, 1, fptr_conn);

    if (count == 0)
        return EOF_BIN;

    // Se é para ignorar os removidos, retorna com flag de vazio
    if (rc->rem == '1'){
        int jump = 4*INT_SIZE + CHAR_SIZE;
        fseek(fptr_conn, jump, SEEK_CUR);    // Pula para o primeiro byte do próximo registro
        return OK_EMPTY;
    }

    fread(&(rc->stack), INT_SIZE, 1, fptr_conn);
    fread(&(rc->idpops), INT_SIZE, 1, fptr_conn);
    fread(&(rc->idpops_conn), INT_SIZE, 1, fptr_conn);
    fread(&(rc->speed), INT_SIZE, 1, fptr_conn);
    fread(&(rc->unit), CHAR_SIZE, 1, fptr_conn);

    return OK;
}


// Printa o registro para tela
void print_reg_conn(const RegConn* rc, int print_idpops){

    if (print_idpops == 1){
        if (rc->idpops == NULL_INT) printf("%s ", NULO_str);
        else printf("%d ", rc->idpops);
    }

    if (rc->idpops_conn == NULL_INT) printf("%s ", NULO_str);
    else printf("%d ", rc->idpops_conn);

    if (rc->speed == NULL_INT) printf("%s ", NULO_str);
    else printf("%d ", rc->speed);

    if (rc->unit == NULL_CHAR) printf("%s\n", NULO_str);
    else printf("%c\n", rc->unit);

}


// Compara dois reg_conn, apenas em um critério, para usar na cmp_regconn
int cmp_regconn_field(const RegConn* rc1, const RegConn* rc2, const int criterion){

    switch (criterion){
        case IDPOPS:
            return int_field_cmp(rc1->idpops, rc2->idpops);

        case IDPOPSCONN:
            return int_field_cmp(rc1->idpops_conn, rc2->idpops_conn);

        case SPEED:      
            return int_field_cmp(rc1->speed, rc2->speed);

        case UNIT:      
            return char_field_cmp(rc1->unit, rc2->unit);
    }

    return return_with_error(ERROR, "cmp_regconn_field", 0);   // Critério inválido, não há diferença entre os registros
}

// Compara dois reg_conn, seguindo varios critérios, para usar no qsort
int cmp_regconn(const void *a, const void *b) {

    const RegConnCmp rpc1 = *(const RegConnCmp *)a;
    const RegConnCmp rpc2 = *(const RegConnCmp *)b;
    
    int result;
    int len = rpc1.criteria_array_len;

    for (int i=0; i<len; i++){
        int criterion = rpc1.criteria_array[i];
        result = cmp_regconn_field(&rpc1.rc, &rpc2.rc, criterion);
        if (result != 0)
            return result;
    }

    return result;
}


// Ordena um array de regconn de acordo com os criterios estabelidos
int sort_reg_conn_array(RegConn* rc_array, int rc_array_len, int* criteria_array, int criteria_array_len){

    RegConnCmp* rcc_array = (RegConnCmp*) malloc(rc_array_len*sizeof(RegConnCmp));

    if (rcc_array == NULL)
        return return_with_error(MEMORY_ERROR, "sort_reg_conn", 0);

    for (int i=0; i<rc_array_len; i++){
        rcc_array[i].rc = rc_array[i];
        rcc_array[i].criteria_array = criteria_array;
        rcc_array[i].criteria_array_len = criteria_array_len;
    }

    qsort(
        rcc_array,
        (size_t) rc_array_len,
        sizeof(RegConnCmp),
        cmp_regconn
    );

    for (int i=0; i<rc_array_len; i++){
        rc_array[i] = rcc_array[i].rc;
    }

    free(rcc_array);

    return OK;
}


// Avança a leitura do arquivo conn até vir um registro não removido
int next_conn(RegConn* rc, FILE* fptr_conn){
    int r;
    do { r = read_reg_conn(rc, fptr_conn); } while (r == OK_EMPTY);
    return r;
}


