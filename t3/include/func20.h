// Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#ifndef FUN20_H
#define FUN20_H

#include "utilst3.h"
#include "reg_pops.h"
#include "reg_conn.h"
#include "header.h"
#include "graphs.h"

void func20();
int shortest_path_with_stop(const Vertex* adjacency_list, int n_vrtx, int idpops_source, int idpops_sink, int idpops_stop);
void dijkstra(const Vertex* adjacency_list, int n_vrtx, int source, int* dist);

#endif