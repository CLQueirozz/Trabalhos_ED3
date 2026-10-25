//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#ifndef RGP_H
#define RGP_H

#include "utilst2.h"
#include "headert2.h"

typedef struct{
    char rem;
    int regSize;
    long int stack;
    int idPoPs;
    char countryAbv[3];
    char namePoPs[50];
    char nameCountry[50];
}RegPops;


int write_reg_pops(const RegPops* reg_pops, FILE* fptr_pops);
int write_reg_pops_as_removed(const RegPops* reg_pops, FILE* fptr_pops);
int read_reg_pops(RegPops* reg_pops, FILE* fptr_pops);
int build_reg_pops_from_csv(char* buffer, RegPops* reg_pops);
RegPops build_reg_pops_from_stdin(char* buffer);
void print_reg_pops(const RegPops* reg_pops);

#endif
