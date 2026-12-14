// Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#ifndef FUN19_H
#define FUN19_H

#include "utilst3.h"
#include "reg_pops.h"
#include "reg_conn.h"
#include "header.h"
#include "graphs.h"

void func19();
int max_flow(const Vertex* adjacency_list, int n_vrtx, int idpops_source, int idpops_sink, int* flow);
int find_augmenting_path(const int* residual, int n_vrtx, int source, int sink, int* parent);

#endif