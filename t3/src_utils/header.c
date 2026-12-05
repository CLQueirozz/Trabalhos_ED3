//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "header.h"

// Header pops default
HeaderPops create_header_pops(){

    HeaderPops hp;
    hp.status = '0';
    hp.next = HEADER_POPS_SIZE;
    hp.stack = -1;
    hp.num_pops = 0;
    hp.removed_count = 0;

    return hp;
}

// Header conn default
HeaderConn create_header_conn(){

    HeaderConn hc;
    hc.status = '0';
    hc.next = 0;
    hc.stack = -1;
    hc.pair_count = 0;
    hc.removed_count = 0;

    return hc;
}

// Escreve header do arquivo pops em disco
// O fptr_pops pode vir apontando para qualquer lugar do arq pops
// O fptr_pops volta apontando para o primeiro byte do primeiro registro do arq pops
int write_header_pops(const HeaderPops* header_pops, FILE* fptr_pops){

    if (fptr_pops == NULL)
        return return_with_error(POPS_FILE_ERROR, "write_header_pops", 1);

    // Volta para o primeiro byte do binário
    fseek(fptr_pops, 0, SEEK_SET);

    fwrite(&(header_pops->status), CHAR_SIZE, 1, fptr_pops);
    fwrite(&(header_pops->stack), LONG_INT_SIZE, 1, fptr_pops);
    fwrite(&(header_pops->next), LONG_INT_SIZE, 1, fptr_pops);
    fwrite(&(header_pops->removed_count), INT_SIZE, 1, fptr_pops);
    fwrite(&(header_pops->num_pops), INT_SIZE, 1, fptr_pops);

    return OK;
}

// Escreve header no arquivo conn
// Obs: fptr_conn irá voltar apontando para o primeiro byte do primeiro registro!!!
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


// Lê header do arquivo pops do disco
// O fptr_pops pode vir apontando para qualquer lugar do arq pops
// O fptr_pops volta apontando para o primeiro byte do primeiro registro do arq pops
int read_header_pops(HeaderPops* header_pops, FILE* fptr_pops){

    if (fptr_pops == NULL)
        return return_with_error(POPS_FILE_ERROR, "read_header_pops", 1);

    // Volta para o primeiro byte do binário
    fseek(fptr_pops, 0, SEEK_SET);

    fread(&(header_pops->status), CHAR_SIZE, 1, fptr_pops);

    if (header_pops->status == '0') 
        return return_with_error(INCONSISTENT_POPS_ERROR, "read_header_pops", 2);

    fread(&(header_pops->stack), LONG_INT_SIZE, 1, fptr_pops);
    fread(&(header_pops->next), LONG_INT_SIZE, 1, fptr_pops);
    fread(&(header_pops->removed_count), INT_SIZE, 1, fptr_pops);
    fread(&(header_pops->num_pops), INT_SIZE, 1, fptr_pops);

    return OK;
}


// Lê header do arquivo conn do disco
// O fptr_conn pode vir apontando para qualquer lugar do arq conn
// O fptr_conn volta apontando para o primeiro byte do primeiro registro do arq conn
int read_header_conn(HeaderConn* hc, FILE* fptr_conn){

    if (fptr_conn == NULL)
        return return_with_error(CONN_FILE_ERROR, "read_header_conn", 1);

    fseek(fptr_conn, 0, SEEK_SET); // Volta para o primeiro byte do binário

    fread(&(hc->status), CHAR_SIZE, 1, fptr_conn);

    if (hc->status == '0')
        return return_with_error(INCONSISTENT_CONN_ERROR, "read_header_conn", 2);

    fread(&(hc->stack), INT_SIZE, 1, fptr_conn);
    fread(&(hc->next), INT_SIZE, 1, fptr_conn);
    fread(&(hc->removed_count), INT_SIZE, 1, fptr_conn);
    fread(&(hc->pair_count), INT_SIZE, 1, fptr_conn);

    return OK;
}


// Abre o arquivo pops e o arquivo conn e lê os headers
// O fptr_pops não deve vir atrelado a algum arquivo já aberto
// O fptr_pops volta apontando para o primeiro byte do primeiro registro do arq pops
int initialize_pops_file(FILE** fptr_pops, char* filename_pops, HeaderPops* hp){
    
    *fptr_pops = fopen(filename_pops, "rb");
    if (*fptr_pops == NULL) 
        return return_with_error(POPS_FILE_ERROR, "initialize_pops_file", 1);

    if (read_header_pops(hp, *fptr_pops) >= ERROR)
        return return_with_error(ERROR, "initialize_pops_file", 2);

    return OK;
}


// Abre o arquivo de conn, se necessário lê o header e marca-o como inconsitente
// O fptr_conn não deve vir atrelado a algum arquivo já aberto
// O fptr_conn volta apontando para o primeiro byte do primeiro registro do arq conn
int initialize_conn_file(FILE** fptr_conn, char* filename_conn, HeaderConn* hc){
    
    *fptr_conn = fopen(filename_conn, "rb");
    if (*fptr_conn == NULL) 
        return return_with_error(CONN_FILE_ERROR, "initialize_conn_file", 1);

    if (read_header_conn(hc, *fptr_conn) >= ERROR)
        return return_with_error(ERROR, "initialize_conn_file", 2);

    return OK;
}
