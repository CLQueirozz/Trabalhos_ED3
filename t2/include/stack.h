//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#ifndef STK_H
#define STK_H

#include "reg_pops.h"
#include "headert2.h"
#include "utilst2.h"


int remove_from_pops(RegPoPs* rp, const long int byteoffset, HeaderPoPs* hp, FILE* fptr_pops);
long int insert_in_pops(RegPoPs* rp, HeaderPoPs* hp, FILE* fptr_pops);

#endif