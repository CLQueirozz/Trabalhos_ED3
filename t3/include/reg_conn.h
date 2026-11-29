//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#ifndef RGC_H
#define RGC_H

#include "utilst3.h"
#include "header.h"

typedef struct{
    char rem;
    int stack;
    int idpops;
    int idpops_conn;
    int speed;
    char unit;
}RegConn;

typedef struct{
    RegConn rc;
    int* criteria_array;
    int criteria_array_len;
}RegConnCmp;

int write_reg_conn(const RegConn* rc, FILE* fptr_conn);
int read_reg_conn(RegConn* rc, FILE* fptr_conn);
void print_reg_conn(const RegConn* rc, int print_idpops);
int sort_reg_conn_array(RegConn* rc_array, int rc_array_len, int* criteria_array, int criteria_array_len);
int next_conn(RegConn* rc, FILE* fptr_conn);

#endif
