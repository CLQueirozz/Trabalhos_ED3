//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "graphs.h"

// Propósito: 
//      Verificar se existe uma junção entre dois registros de arquivos diferentes
//      Avançar os ponteiros de arquivos para encontrar as próximas junções mais rapidamente
// Ponteiros: 
//      fptr_conn e fptr_pops: Pode voltar avançado 1 ou mais registros a depender do estado da junção
//      rc e rp: Pode voltar avançado com outro conteúdo a depender do estado da junção
// Retorno: Algum enum CODES (OK, MATCH, NOT_MATCH, EOF_*, ERROR)
int check_join(RegPops* rp, RegConn* rc, FILE* fptr_pops, FILE* fptr_conn, int premove){

    int conn_read_result = 0;
    int pops_read_result = 0;

    // É necessário ler do arquivo conn antes de verificar os idpops
    if (premove > 0){
        conn_read_result = next_conn(rc, fptr_conn);

        if (conn_read_result >= ERROR)
            return return_with_error(ERROR, "check_join", 0);
        
        if (conn_read_result == EOF_CONN)
            return EOF_CONN;    
    }

    // É necessário ler do arquivo pops (e também do conn, que já leu acima) antes de verificar os idpops
    if (premove > 1){
        pops_read_result = next_pops(rp, fptr_pops);

        if (pops_read_result >= ERROR)
            return return_with_error(ERROR, "check_join", 1);
        
        if (pops_read_result == EOF_POPS)
            return EOF_POPS;
    }

    // Não existe junção e é necessário avançar o conn
    if (rp->idpops > rc->idpops){

        conn_read_result = next_conn(rc, fptr_conn);

        if (conn_read_result >= ERROR)
            return return_with_error(ERROR, "check_join", 2);
        
        if (conn_read_result == EOF_CONN)
            return EOF_CONN;

        return NOT_MATCH;
    }

    // Não existe junção e é necessário avançar o pops
    else if (rp->idpops < rc->idpops){

        pops_read_result = next_pops(rp, fptr_pops);

        if (pops_read_result >= ERROR)
            return return_with_error(ERROR, "check_join", 3);
        
        if (pops_read_result == EOF_POPS)
            return EOF_POPS;

        return NOT_MATCH;
    }

    // Existe junção
    else
        return MATCH; // O próximo check_join deve vir com premove 1!!!
    
}

// Propósito: Gerar a lista de adjacências do grafo não direcionado ...
// com todos os registros pops com alguma conexão como vértices
// Ponteiros: 
//      adjacency_list: Vetor, precisa já vir alocado, volta com todos os vértices que tem pelo menos alguma conexão
//      n_vrtx: Volta com a quantidade de vértices realmente preenchida do vetor adjacency_list
//      fptr_pops e fptr_conn: Voltam no fim dos seus respectivos arquivos
// Retorno: Algum enum CODES (OK, ERROR)
int build_graph(Vertex* adjacency_list, int* n_vrtx, FILE* fptr_pops, FILE* fptr_conn){

    RegPops rp;
    RegConn rc;

    int next_available_index = 0;   // Contador para saber ONDE inserir os novos vértices na lista de adjacência
    int last_idpops = -1;   // Guarda o último idpops visto para saber QUANDO avançar uma posição na lista de adjacência
    int premove = -1;

    int join_result = check_join(&rp, &rc, fptr_pops, fptr_conn, 2);

    // Conexões idpops -> idpopsconn
    while ((join_result != EOF_CONN) && (join_result != EOF_POPS)){

        // Erro ao ler de um dos binarios
        if (join_result >= ERROR)
            return return_with_error(ERROR, "build_graph", 0);

        if (rp.idpops != last_idpops){
            adjacency_list[next_available_index].rp = rp;
            adjacency_list[next_available_index].color = WHITE;
            adjacency_list[next_available_index].edges_begin = NULL;

            last_idpops = rp.idpops;
            next_available_index++;               
        }

        // Existe conexão entre os registros
        if (join_result == MATCH){
            if (insert_new_edge(&(adjacency_list[next_available_index-1]), &rc) >= ERROR)
                return return_with_error(ERROR, "build_graph", 1);

            premove = 1;

        }

        // Não existe conexão entre os registros
        if (join_result == NOT_MATCH)
            premove = 0;
        
        join_result = check_join(&rp, &rc, fptr_pops, fptr_conn, premove);
    }

    // Pega os ultimos idpops
    if (join_result != EOF_POPS){
        int pops_r = next_pops(&rp, fptr_pops);

        while (pops_r != EOF_POPS){
            adjacency_list[next_available_index].rp = rp;
            adjacency_list[next_available_index].color = WHITE;
            adjacency_list[next_available_index].edges_begin = NULL;
            next_available_index++;
            pops_r = next_pops(&rp, fptr_pops);
        }

        if (pops_r >= ERROR){
            return return_with_error(ERROR, "build_graph", 2);
        }
    }

    // Conexões idpopsconn -> idpops
    for (int i = 0; i < next_available_index; i++){

        Edge* current = adjacency_list[i].edges_begin;

        while (current != NULL){
            int idpopsconn_index = find_index(adjacency_list, next_available_index, current->idpops_conn);

            // Não existe esse vértice, logo não tem como criar uma lista para ele
            if (idpopsconn_index == -1){
                current = current->next;
                continue;
            }

            rc.idpops_conn = adjacency_list[i].rp.idpops;
            rc.speed = edge_speed_mbps(current); // Tem q converter de volta para int para usar o rc na insert_new_edge
            rc.unit = 'M';

            // Se ainda não existe a aresta idpopsconn -> idpops, insere-a
            if (has_edge(&(adjacency_list[idpopsconn_index]), rc.idpops_conn) == 0){
                if (insert_new_edge(&(adjacency_list[idpopsconn_index]), &rc) >= ERROR)
                    return return_with_error(ERROR, "build_graph", 1);
            }

            current = current->next;

        }
    }

    // Remove os ermitãos (ermitães? ermitões?)
    int cursor = 0;
    for (int k = 0; k < next_available_index; k++){
        if (adjacency_list[k].edges_begin != NULL){
            if (cursor != k)
                adjacency_list[cursor] = adjacency_list[k];
            cursor++;
        }
    }

    *n_vrtx = cursor;

    return OK;
}


// Propósito: Inserir uma nova aresta na lista de adjacência do vértice
// Ponteiros: vrtx: Volta com uma nova aresta em sua lista encadeada
// Retorno: Algum enum CODES (OK, MEMORY_ERROR)
int insert_new_edge(Vertex* vrtx, const RegConn* rc){

    // Aloca a nova aresta
    Edge* new_edge = (Edge*)malloc(sizeof(Edge));

    if (new_edge == NULL)
        return return_with_error(MEMORY_ERROR, "insert_new_edge", 0); 
    
    new_edge->next = NULL;
    new_edge->idpops_conn = rc->idpops_conn;

    // Converte a velocidade para Gbps, caso necessário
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

    // Percorre a lista encadeada até achar a posição ideal da nova aresta (ordenação ASC idpops_conn)
    while (previous->next != NULL && previous->next->idpops_conn < rc->idpops_conn)
        previous = previous->next;

    new_edge->next = previous->next;
    previous->next = new_edge;

    return OK;
}


// Propósito: Liberar memória alocada dinâmicamente para as listas encadeadas dos vértices
// Ponteiros: 
//      adjacency_list: Vetor que possui n_vrtx listas encadeadas atreladas, que serão liberadas da memória
void free_graph(Vertex* adjacency_list, int n_vrtx){

    for (int i = 0; i<n_vrtx; i ++){

        Edge* current = adjacency_list[i].edges_begin;
        
        while (current != NULL) {
            Edge *next = current->next;
            free(current);
            current = next;
        }

    }
}


// Propósito: Mostrar os vértices e as suas respectivas arestas do grafo
void print_graph(const Vertex* adjacency_list, int n_vrtx){

    for (int i = 0; i<n_vrtx; i++){

        Edge* current = adjacency_list[i].edges_begin;

        print_reg_pops(&(adjacency_list[i].rp), '\0');
        
        while (current != NULL) {
            print_edge(current);
            current = current->next;
        } 
        
        printf("\n");
    }
}


// Propósito: Mostrar uma aresta do grafo
void print_edge(const Edge* edge){

    if (edge->idpops_conn != NULL_INT) printf(" %d ", edge->idpops_conn);
    else printf(" %s ", NULO_str);

    if (edge->speed_gbps != NULL_INT) printf("%d Mbps", (int)(1024 * edge->speed_gbps));
    else printf("%s", NULO_str);

}


// Propósito: Encontrar a posição do idpops no vetor de vértices (busca binária)
// Retorno: Indice do idpops procurado ou -1 caso ele não esteja presente
int find_index(const Vertex* adjacency_list, int n_vrtx, int idpops){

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


// Propósito: Verificar se o vértice já possui uma aresta com o idpops_conn
// Retorno: 1 se a aresta já existe, 0 se não existe
int has_edge(const Vertex* vrtx, int idpops_conn){

    Edge* current = vrtx->edges_begin;

    while (current != NULL && current->idpops_conn < idpops_conn)
        current = current->next;
    

    if (current == NULL || current->idpops_conn > idpops_conn)
        return 0;

    return 1;
}


// Propósito: Converter a velocidade de uma aresta de Gbps para Mbps
// Retorno: Velocidade da aresta em Mbps, ou NULL_INT caso seja nula
int edge_speed_mbps(const Edge* edge){

    if (edge->speed_gbps == NULL_INT)
        return NULL_INT;

    return (int)(1024 * edge->speed_gbps);
}
