//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "reg_conn.h"


// Propósito: Escrever registro do arquivo conn em disco 
// Ponteiros: 
//      fptr_conn: Deve vir apontando para o primeiro byte do registro que será escrito no arquivo conn e ...
//          volta apontando para o primeiro byte do sucessor do registro que será escrito no arquivo conn
// Retorno: Algum enum CODES (OK, CONN_FILE_ERROR)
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


// Propósito: Ler registro do arquivo conn em disco 
// Ponteiros: 
//      fptr_conn: Deve vir apontando para o primeiro byte do registro que será lido do arquivo conn e ...
//          volta apontando para o primeiro byte do sucessor do registro que será lido do arquivo conn
//      rc: Volta com o conteúdo do registro lido do disco
// Retorno: Algum enum CODES (OK, OK_EMPTY, CONN_FILE_ERROR, EOF_CONN)
int read_reg_conn(RegConn* rc, FILE* fptr_conn){

    if (fptr_conn == NULL)
        return return_with_error(CONN_FILE_ERROR, "read_reg_conn", 1);

    size_t count = fread(&(rc->rem), 1, 1, fptr_conn);

    if (count == 0)
        return EOF_CONN;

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


// Propósito: Printar o registro conn para tela
void print_reg_conn(const RegConn* rc, int print_idpops){

    if (print_idpops == 1){
        if (rc->idpops == NULL_INT) printf("%s ", NULO_str);
        else printf("%d ", rc->idpops);
    }

    if (rc->idpops_conn == NULL_INT) printf("%s ", NULO_str);
    else printf("%d ", rc->idpops_conn);

    if (rc->speed == NULL_INT) printf("%s ", NULO_str);
    else printf("%d ", rc->speed);

    if (rc->unit == NULL_CHAR) printf("%s", NULO_str);
    else printf("%c", rc->unit);

}


// Propósito: Comparar dois registros conn de acordo com um criterio simbólico do enum FIELD
// Retorno: 1 se o campo escolhido do rc1 for maior que o do rc2, -1 se for menor, e 0 se forem idênticos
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
}


// Propósito: Comparar dois registros conn de acordo com uma série de critérios ordenados
// Retorno: 1 se o registro a for maior que o registro b seguindo a ordem dos critérios providenciados ...
// -1 se for menor e 0 se forem idênticos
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


// Propósito: Ordenar um array de regconn de acordo com os criterios estabelidos
// Ponteiros: 
//      rc_array: Vetor de regconn lidos do arquivo conn, volta ordenado de acordo com os critérios do criteria_array
// Retorno: Algum enum CODES (OK, MEMORY_ERROR)
int sort_reg_conn_array(RegConn* rc_array, int rc_array_len, int* criteria_array, int criteria_array_len){

    RegConnCmp* rcc_array = (RegConnCmp*) malloc(rc_array_len*sizeof(RegConnCmp));

    if (rcc_array == NULL)
        return return_with_error(MEMORY_ERROR, "sort_reg_conn", 0);

    // Copia o reg_conn, os critérios e quantos critérios para cada um dos registros anteriores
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


// Propósito: Avançar a leitura do arquivo conn até vir um registro não removido
// Ponteiros: 
//      fptr_conn: Deve vir apontando para o primeiro byte de um registro do arquivo conn ...
//          volta apontando para o primeiro byte do sucessor do primeiro registro não removido encontrado no arquivo conn
//      rc: Volta com o conteúdo do primeiro registro não removido encontrado
// Retorno: Algum enum CODES (OK, CONN_FILE_ERROR, EOF_CONN)
int next_conn(RegConn* rc, FILE* fptr_conn){
    int r;
    do { r = read_reg_conn(rc, fptr_conn); } while (r == OK_EMPTY);
    return r;
}