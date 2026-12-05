//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "graphs.h"

// Verifica se é possível fazer o JOIN de dois registros de arquivos diferentes
// Os primeiros registros de cada arquivo já tem que estar lidos!
int check_join(RegPops* rp, RegConn* rc, FILE* fptr_pops, FILE* fptr_conn, int premove){

    int conn_read_result = 0;
    int pops_read_result = 0;

    // É necessário ler do arquivo conn antes de verificar os idpops
    if (premove == 1){
        conn_read_result = next_conn(rc, fptr_conn);

        if (conn_read_result >= ERROR)
            return return_with_error(ERROR, "check_join", 0);
        
        if (conn_read_result == EOF_BIN)
            return EOF_BIN;    
    }

    // É necessário ler do arquivo pops e do conn antes de verificar os idpops
    if (premove == 2){
        conn_read_result = next_conn(rc, fptr_conn);
        pops_read_result = next_pops(rp, fptr_pops);

        if (conn_read_result >= ERROR || pops_read_result >= ERROR)
            return return_with_error(ERROR, "check_join", 1);
        
        if (conn_read_result == EOF_BIN || pops_read_result == EOF_BIN)
            return EOF_BIN;
    }

    // É necessário avançar o conn
    if (rp->idpops > rc->idpops){

        conn_read_result = next_conn(rc, fptr_conn);

        if (conn_read_result >= ERROR)
            return return_with_error(ERROR, "check_join", 2);
        
        if (conn_read_result == EOF_BIN)
            return EOF_BIN;    

        return NOT_MATCH;
    }

    // É necessário avançar o pops
    else if (rp->idpops < rc->idpops){

        pops_read_result = next_pops(rp, fptr_pops);

        if (pops_read_result >= ERROR)
            return return_with_error(ERROR, "check_join", 3);
        
        if (pops_read_result == EOF_BIN)
            return EOF_BIN;

        return NOT_MATCH;
    }

    // O próximo check_join vem com premove 1
    else
        return MATCH;
    
}

// Gera a lista de adjacências
int build_graph(Vertex* adjacency_list, int* final_len, FILE* fptr_pops, FILE* fptr_conn){

    RegPops rp;
    RegConn rc;

    int last_idpops = -1;
    int join_result = check_join(&rp, &rc, fptr_pops, fptr_conn, 2);

    int i = 0;

    while (join_result != EOF_BIN){

        // Erro ao ler de um dos binarios
        if (join_result >= ERROR)
            return return_with_error(ERROR, "build_graph", 0);

        // Existe conexão entre os registros
        if (join_result == MATCH){

            // A conexão é com um idpops novo: avança o vetor de vértices
            if (rp.idpops != last_idpops){
                if (last_idpops != -1)
                    i++;

                last_idpops = rp.idpops;

                adjacency_list[i].rp = rp;
                adjacency_list[i].color = WHITE;
                adjacency_list[i].edges_begin = NULL;
            }

            if (insert_new_edge(&(adjacency_list[i]), &rc) >= ERROR)
                return return_with_error(ERROR, "build_graph", 1);

            join_result = check_join(&rp, &rc, fptr_pops, fptr_conn, 1);

        }

        // Não existe conexão entre os registros
        if (join_result == NOT_MATCH){
            join_result = check_join(&rp, &rc, fptr_pops, fptr_conn, 0);
        }

    }

    // Caso nenhum registro tenha feito junção
    *final_len = (last_idpops == -1) ? -1 : i;

    return OK;
}


// Coloca uma nova aresta na lista de adjacência do vértice
int insert_new_edge(Vertex* vrtx, const RegConn* rc){

    Edge* new_edge = (Edge*)malloc(sizeof(Edge));

    if (new_edge == NULL)
        return return_with_error(MEMORY_ERROR, "insert_new_edge", 0); 
    
    new_edge->next = NULL;
    new_edge->idpops_conn = rc->idpops_conn;

    if (rc->speed != NULL_INT)
        new_edge->speed_gbps = rc->unit == 'G' ? (double) rc->speed : ((double) rc->speed/1024.0);
    
    else
        new_edge->speed_gbps = (double) NULL_INT;

    Edge** begin = &(vrtx->edges_begin);

    // Caso a lista esteja vazia, ou o primeiro idpops_conn da lista seja menor que o que estamos inserindo
    if ((*begin) == NULL || rc->idpops_conn < (*begin)->idpops_conn) {
        new_edge->next = (*begin);
        (*begin) = new_edge;
        return OK;
    }

    Edge *previous = (*begin);

    while (previous->next != NULL && previous->next->idpops_conn < rc->idpops_conn)
        previous = previous->next;

    new_edge->next = previous->next;
    previous->next = new_edge;

    return OK;
}


// Libera a memória das listas encadeadas dos grafos
void free_graph(Vertex* adjacency_list, int n_vrtx){

    for (int i = 0; i<=n_vrtx; i ++){

        Edge* current = adjacency_list[i].edges_begin;
        
        while (current != NULL) {
            Edge *next = current->next;
            free(current);
            current = next;
        }

    }
}


// Mostra os vértices e as suas respectivas arestas do grafo
void print_graph(Vertex* adjacency_list, int n_vrtx){

    for (int i = 0; i<=n_vrtx; i ++){

        print_reg_pops(&(adjacency_list[i].rp), '\0');

        Edge* current = adjacency_list[i].edges_begin;
        
        while (current != NULL) {
            print_edge(current);
            current = current->next;
        }

        printf("\n");
    }
}

// Mostra uma aresta do grafo
void print_edge(Edge* edge){

    if (edge->idpops_conn != NULL_INT) printf(" %d ", edge->idpops_conn);
    else printf(" %s ", NULO_str);

    if (edge->speed_gbps != NULL_INT) printf("%d Mbps", (int)(1024 * edge->speed_gbps));
    else printf("%s", NULO_str);

}


// Retorna a posição do idpops no vetor de vértices (busca binária), ou -1 caso não exista
int find_index(Vertex* adjacency_list, int n_vrtx, int idpops){

    int begin = 0;
    int end = n_vrtx - 1;

    while (begin <= end){
        int middle = (begin + end) / 2;

        if (adjacency_list[middle].rp.idpops == idpops)
            return middle;

        if (adjacency_list[middle].rp.idpops < idpops)
            begin = middle + 1;

        else
            end = middle - 1;
    }

    return -1;
}


// Verifica se o vértice já tem aresta para o idpops_conn
int has_edge(Vertex* vrtx, int idpops_conn){

    Edge* current = vrtx->edges_begin;

    while (current != NULL){
        if (current->idpops_conn == idpops_conn)
            return 1;

        current = current->next;
    }

    return 0;
}


// Gera a lista de adjacências do grafo não direcionado, com todos os registros pops como vértices
// O n_vrtx volta com a quantidade de vértices
int build_undirected_graph(Vertex* adjacency_list, int* n_vrtx, FILE* fptr_pops, FILE* fptr_conn){

    RegPops rp;
    RegConn rc;

    int read_result;
    int i = 0;

    while ((read_result = next_pops(&rp, fptr_pops)) == OK){
        adjacency_list[i].rp = rp;
        adjacency_list[i].color = WHITE;
        adjacency_list[i].edges_begin = NULL;
        i++;
    }

    *n_vrtx = i;

    if (read_result >= ERROR)
        return return_with_error(ERROR, "build_undirected_graph", 0);

    while ((read_result = next_conn(&rc, fptr_conn)) == OK){

        int u = find_index(adjacency_list, i, rc.idpops);
        int v = find_index(adjacency_list, i, rc.idpops_conn);

        // Ignora conexões com pops inexistente, consigo mesmo ou já inseridas no sentido contrário
        if (u == -1 || v == -1 || u == v || has_edge(&(adjacency_list[u]), rc.idpops_conn))
            continue;

        if (insert_new_edge(&(adjacency_list[u]), &rc) >= ERROR)
            return return_with_error(ERROR, "build_undirected_graph", 1);

        // Aresta no sentido contrário
        RegConn inverted_rc = rc;
        inverted_rc.idpops = rc.idpops_conn;
        inverted_rc.idpops_conn = rc.idpops;

        if (insert_new_edge(&(adjacency_list[v]), &inverted_rc) >= ERROR)
            return return_with_error(ERROR, "build_undirected_graph", 2);
    }

    if (read_result >= ERROR)
        return return_with_error(ERROR, "build_undirected_graph", 3);

    return OK;
}


// Retorna a velocidade da aresta em Mbps, ou NULL_INT caso seja nula
int edge_speed_mbps(Edge* edge){

    if (edge->speed_gbps == NULL_INT)
        return NULL_INT;

    return (int)(1024 * edge->speed_gbps);
}
