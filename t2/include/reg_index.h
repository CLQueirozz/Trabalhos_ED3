//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#ifndef RGI_H
#define RGI_H

#include "utilst2.h"
#include "headert2.h"


typedef struct{
    int idPoPs;
    long int byteOffSet;
}RegIndex;

int write_reg_index(const RegIndex* reg_index, FILE* fptr_index);
int read_reg_index(RegIndex* reg_index, FILE* fptr_index);


#endif