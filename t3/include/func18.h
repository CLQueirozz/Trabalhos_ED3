// Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#ifndef FUN18_H
#define FUN18_H

#include "utilst3.h"
#include "reg_pops.h"
#include "reg_conn.h"
#include "header.h"
#include "graphs.h"

void func18();
void count_cycles(Vertex* adjacency_list, int n_vrtx, int origin, int current, int path_len, int* n_cycles);

#endif