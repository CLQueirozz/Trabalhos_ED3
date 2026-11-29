//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#ifndef RGP_H
#define RGP_H

#include "utilst3.h"
#include "header.h"

typedef struct{
    char rem;
    int reg_size;
    long int stack;
    int idpops;
    char country_abv[3];
    char name_pops[50];
    char name_country[50];
}RegPops;

typedef struct{
    RegPops rp;
    int* criteria_array;
    int criteria_array_len;
}RegPopsCmp;


int write_reg_pops(const RegPops* rp, FILE* fptr_pops);
int read_reg_pops(RegPops* rp, FILE* fptr_pops);
void print_reg_pops(const RegPops* rp, char end_of_line);
int sort_reg_pops_array(RegPops* rp_array, int rp_array_len, int* criteria_array, int criteria_array_len);
int next_pops(RegPops* rp, FILE* fptr_pops);

#endif
