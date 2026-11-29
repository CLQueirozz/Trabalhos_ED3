//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#ifndef STK_H
#define STK_H

#include "reg_popst2.h"
#include "headert2.h"
#include "filtert2.h"
#include "list.h"
#include "utilst2.h"


int remove_from_pops(RegPoPs* regpops, const long int byteoffset, HeaderPoPs* headerpops, FILE* fptr_pops);
long int insert_in_pops(RegPoPs* regpops, HeaderPoPs* headerpops, FILE* fptr_pops);
int update_regpops(RegPoPs* old_rp, HeaderPoPs* hp, FILE* fptr_pops, Filter* update, Node* begin, long int offset);

#endif