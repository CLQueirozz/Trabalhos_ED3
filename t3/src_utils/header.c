//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "header.h"


// Propósito: Escrever cabeçalho do arquivo pops em disco
// Ponteiros: 
//      fptr_pops: Pode vir apontando para qualquer lugar do arq pops e ...
//      volta apontando para o primeiro byte do primeiro registro do arq pops
// Retorno: Algum enum CODES (OK, POPS_FILE_ERROR)
int write_header_pops(const HeaderPops* hp, FILE* fptr_pops){

    if (fptr_pops == NULL)
        return return_with_error(POPS_FILE_ERROR, "write_header_pops", 1);

    // Volta para o primeiro byte do binário
    fseek(fptr_pops, 0, SEEK_SET);

    fwrite(&(hp->status), CHAR_SIZE, 1, fptr_pops);
    fwrite(&(hp->stack), LONG_INT_SIZE, 1, fptr_pops);
    fwrite(&(hp->next), LONG_INT_SIZE, 1, fptr_pops);
    fwrite(&(hp->removed_count), INT_SIZE, 1, fptr_pops);
    fwrite(&(hp->num_pops), INT_SIZE, 1, fptr_pops);

    return OK;
}


// Propósito: Escrever cabeçalho do arquivo conn em disco
// Ponteiros: 
//      fptr_conn: Pode vir apontando para qualquer lugar do arq conn e ...
//      volta apontando para o primeiro byte do primeiro registro do arq conn
// Retorno: Algum enum CODES (OK, CONN_FILE_ERROR)
int write_header_conn(const HeaderConn* hc, FILE* fptr_conn){
    if (fptr_conn == NULL)
        return return_with_error(CONN_FILE_ERROR, "write_header_conn", 1);

    fseek(fptr_conn, 0, SEEK_SET); // Volta para o primeiro byte do binário

    fwrite(&(hc->status), CHAR_SIZE, 1, fptr_conn);
    fwrite(&(hc->stack), INT_SIZE, 1, fptr_conn);
    fwrite(&(hc->next), INT_SIZE, 1, fptr_conn);
    fwrite(&(hc->removed_count), INT_SIZE, 1, fptr_conn);
    fwrite(&(hc->pair_count), INT_SIZE, 1, fptr_conn);

    return OK;
}


// Propósito: 
//      Ler cabeçalho do arquivo pops em disco
//      Verificar consistência do arquivo pops
// Ponteiros: 
//      fptr_pops: Pode vir apontando para qualquer lugar do arq pops e ...
//      volta apontando para o primeiro byte do primeiro registro do arq pops
//      hp: Volta com o conteúdo do cabeçalho em disco, caso ele esteja consistente
// Retorno: Algum enum CODES (OK, POPS_FILE_ERROR, INCONSISTENT_POPS_ERROR)
int read_header_pops(HeaderPops* hp, FILE* fptr_pops){

    if (fptr_pops == NULL)
        return return_with_error(POPS_FILE_ERROR, "read_header_pops", 1);

    // Volta para o primeiro byte do binário
    fseek(fptr_pops, 0, SEEK_SET);

    fread(&(hp->status), CHAR_SIZE, 1, fptr_pops);

    if (hp->status == '0') 
        return return_with_error(INCONSISTENT_POPS_ERROR, "read_header_pops", 2);

    fread(&(hp->stack), LONG_INT_SIZE, 1, fptr_pops);
    fread(&(hp->next), LONG_INT_SIZE, 1, fptr_pops);
    fread(&(hp->removed_count), INT_SIZE, 1, fptr_pops);
    fread(&(hp->num_pops), INT_SIZE, 1, fptr_pops);

    return OK;
}


// Propósito: 
//      Ler cabeçalho do arquivo conn em disco
//      Verificar consistência do arquivo conn
// Ponteiros: 
//      fptr_conn: Pode vir apontando para qualquer lugar do arq conn e ...
//      volta apontando para o primeiro byte do primeiro registro do arq conn
//      hc: Volta com o conteúdo do cabeçalho em disco, caso ele esteja consistente
// Retorno: Algum enum CODES (OK, CONN_FILE_ERROR, INCONSISTENT_CONN_ERROR)
int read_header_conn(HeaderConn* hc, FILE* fptr_conn){

    if (fptr_conn == NULL)
        return return_with_error(CONN_FILE_ERROR, "read_header_conn", 1);

    fseek(fptr_conn, 0, SEEK_SET); // Volta para o primeiro byte do binário

    fread(&(hc->status), CHAR_SIZE, 1, fptr_conn);

    if (hc->status == '0')
        return_with_error(INCONSISTENT_CONN_ERROR, "read_header_conn", 2);

    fread(&(hc->stack), INT_SIZE, 1, fptr_conn);
    fread(&(hc->next), INT_SIZE, 1, fptr_conn);
    fread(&(hc->removed_count), INT_SIZE, 1, fptr_conn);
    fread(&(hc->pair_count), INT_SIZE, 1, fptr_conn);

    return OK;
}


// Propósito: 
//      Abrir o arquivo pops para leitura 
// Ponteiros: 
//      fptr_pops: Não deve vir atrelado a algum arquivo já aberto e ...
//      volta apontando para o primeiro byte do primeiro registro do arq pops
//      hp: Volta com o conteúdo do cabeçalho em disco, caso ele esteja consistente
// Retorno: Algum enum CODES (OK, ERROR, POPS_FILE_ERROR)
int initialize_pops_file(FILE** fptr_pops, const char* filename_pops, HeaderPops* hp){
    
    *fptr_pops = fopen(filename_pops, "rb");
    if (*fptr_pops == NULL) 
        return return_with_error(POPS_FILE_ERROR, "initialize_pops_file", 1);

    if (read_header_pops(hp, *fptr_pops) >= ERROR)
        return return_with_error(ERROR, "initialize_pops_file", 2);

    return OK;
}


// Propósito: 
//      Abrir o arquivo conn para leitura 
// Ponteiros: 
//      fptr_conn: Não deve vir atrelado a algum arquivo já aberto e ...
//      volta apontando para o primeiro byte do primeiro registro do arq conn
//      hc: Volta com o conteúdo do cabeçalho em disco, caso ele esteja consistente
// Retorno: Algum enum CODES (OK, ERROR, CONN_FILE_ERROR)
int initialize_conn_file(FILE** fptr_conn, const char* filename_conn, HeaderConn* hc){
    
    *fptr_conn = fopen(filename_conn, "rb");
    if (*fptr_conn == NULL) 
        return return_with_error(CONN_FILE_ERROR, "initialize_conn_file", 0);

    if (read_header_conn(hc, *fptr_conn) >= ERROR)
        return return_with_error(ERROR, "initialize_conn_file", 1);

    return OK;
}
