//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "func18.h"

// Propósito: Contar ciclos no grafo
void func18(){

    // Separa o comando em arquivoEntrada1.bin nomeCampo1 arquivoEntrada2.bin nomeCampo2
    char* token;
    
    token = strtok(NULL, " ");  // Nome do arquivo entrada bin 1 (Arquivo pops do segundo trabalho !!!)
    char filename_pops_bin[30];
    strcpy(filename_pops_bin, token);

    token = strtok(NULL, " ");  // Nome do campo 1
    char pops_field[30];
    strcpy(pops_field, token);

    token = strtok(NULL, " ");  // Nome do arquivo entrada bin 1 (Arquivo conn do primeiro trabalho !!!)
    char filename_conn_bin[30];
    strcpy(filename_conn_bin, token);

    token = strtok(NULL, " \n\r");  // Nome do campo 2
    char conn_field[30];
    strcpy(conn_field, token);

    // Abre os arquivos e lê os headers
    FILE* fptr_pops = NULL;
    HeaderPops hp;
    FILE* fptr_conn = NULL;
    HeaderConn hc;

    if (initialize_pops_file(&fptr_pops, filename_pops_bin, &hp) >= ERROR)
        exit_with_error(fptr_pops, NULL, 0);

    if (initialize_conn_file(&fptr_conn, filename_conn_bin, &hc) >= ERROR)
        exit_with_error(fptr_pops, fptr_conn, 10);

    // Instancia a lista de adjacência do tamanho do número de registros não removidos do arquivo pops
    Vertex adjacency_list[hp.num_pops];
    int n_vrtx = 0; // Quantidade de vértices do grafo

    if (build_graph(adjacency_list, &n_vrtx, fptr_pops, fptr_conn) >= ERROR){
        free_graph(adjacency_list, n_vrtx);
        exit_with_error(fptr_pops, fptr_conn, 20);
    }

    int n_cycles = 0;

    // Conta os ciclos que começam em cada vértice
    for (int i = 0; i < n_vrtx; i++){
        adjacency_list[i].color = GRAY;
        count_cycles(adjacency_list, n_vrtx, i, i, 1, &n_cycles);
        adjacency_list[i].color = WHITE;
    }

    // Cada ciclo é encontrado duas vezes, uma em cada sentido
    n_cycles /= 2;

    printf("Quantidade de ciclos: %d\n", n_cycles);

    // Libera memória, fecha arquivos
    free_graph(adjacency_list, n_vrtx);

    fclose(fptr_pops);
    fclose(fptr_conn);

}


// Propósito: Contar os ciclos que começam e terminam no vértice origin, passando só por vértices de posição maior que a dele
// Ponteiros: 
//      adjacency_list: Volta com as mesmas cores de antes (usa GRAY temporariamente para marcar o caminho atual)
//      n_cycles: Volta incrementado com a quantidade de ciclos encontrados a partir da origem
void count_cycles(Vertex* adjacency_list, int n_vrtx, int origin, int current, int path_len, int* n_cycles){

    Edge* edge = adjacency_list[current].edges_begin;

    while (edge != NULL){

        int next = find_index(adjacency_list, n_vrtx, edge->idpops_conn);

        // Voltou para a origem com pelo menos 3 vértices no caminho
        if (next == origin && path_len >= 3)
            (*n_cycles)++;

        else if (next > origin && adjacency_list[next].color == WHITE){
            adjacency_list[next].color = GRAY;
            count_cycles(adjacency_list, n_vrtx, origin, next, path_len + 1, n_cycles);
            adjacency_list[next].color = WHITE;
        }

        edge = edge->next;
    }
}