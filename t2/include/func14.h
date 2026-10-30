// Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#ifndef FUN14_H
#define FUN14_H

#include "utilst2.h"
#include "reg_pops.h"
#include "list.h"
#include "headert2.h"
#include "filter.h"
#include "stack.h"

void func14();
int update_regpops(RegPoPs* old_rp, HeaderPoPs* hp, FILE* fptr_pops, Filter* update, Node* begin, long int offset);
void exit_14(FILE* fptr_pops, FILE* fptr_index, Node* begin, Filter* filters, Filter* updates, int n_updates, int error_place);
  

#endif