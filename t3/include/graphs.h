// Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#ifndef GRP_H
#define GRP_H

#include "utilst3.h"
#include "reg_pops.h"
#include "reg_conn.h"

enum COLORS {
    BLACK,
    GRAY,
    WHITE
};

typedef struct Edge {
    int idpops_conn;
    double speed_gbps;
    struct Edge* next;
} Edge;

typedef struct {
    RegPops rp;
    enum COLORS color;
    Edge* edges_begin;
} Vertex;


int check_join(RegPops* rp, RegConn* rc, FILE* fptr_pops, FILE* fptr_conn, int premove);
int build_graph(Vertex* adjacency_list, int* final_len, FILE* fptr_pops, FILE* fptr_conn);
int insert_new_edge(Vertex* vrtx, const RegConn* rc);
void free_graph(Vertex* adjacency_list, int n_vrtx);
void print_graph(Vertex* adjacency_list, int n_vrtx);
void print_edge(Edge* edge);
int find_index(Vertex* adjacency_list, int n_vrtx, int idpops);
int has_edge(Vertex* vrtx, int idpops_conn);
int build_undirected_graph(Vertex* adjacency_list, int* n_vrtx, FILE* fptr_pops, FILE* fptr_conn);
int edge_speed_mbps(Edge* edge);

#endif