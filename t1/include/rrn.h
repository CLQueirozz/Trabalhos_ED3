//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#ifndef RRN_H
#define RRN_H

#include "reg.h"
#include "header.h"
#include "utils.h"

int stack_rrn(int rrn, Header *header, FILE* fptr);
int unstack_rrn(int rrn, Header *header, FILE* fptr);

#endif