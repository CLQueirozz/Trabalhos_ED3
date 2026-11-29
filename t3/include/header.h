//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#ifndef HDR_H
#define HDR_H

#include "utilst3.h"

typedef struct{
    char status;
    long int stack;
    long int next;
    int removed_count;
    int num_pops;
}HeaderPops;


typedef struct{
    char status;
    int stack;
    int next;
    int removed_count;
    int pair_count;
}HeaderConn;


HeaderPops create_header_pops();
HeaderConn create_header_conn();
int write_header_pops(const HeaderPops* header_pops, FILE* fptr_pops);
int write_header_conn(const HeaderConn* hc, FILE* fptr_conn);
int read_header_pops(HeaderPops* header_pops, FILE* fptr_pops);
int read_header_conn(HeaderConn* hc, FILE* fptr_conn);
int initialize_pops_file(FILE** fptr_pops, char* filename_pops, HeaderPops* hp);
int initialize_conn_file(FILE** fptr_conn, char* filename_conn, HeaderConn* hc);



#endif