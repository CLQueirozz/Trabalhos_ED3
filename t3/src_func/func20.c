//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "func20.h"

// Propósito: Achar distância minima em um grafo, fazendo uma parada obrigatória
void func20(){

    // Separa o comando em arquivoEntrada1.bin nomeCampo1 arquivoEntrada2.bin nomeCampo2 n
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

    token = strtok(NULL, " ");  // Nome do campo 2
    char conn_field[30];
    strcpy(conn_field, token);

    token = strtok(NULL, " \n\r");  // Quantas vezes é para executar
    int n_searches = atoi(token);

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

    int results[n_searches][4];

    for (int i=0; i<n_searches; i++){
        char buffer[31];
        fgets(buffer, 29, stdin);

        token = strtok(buffer, " ");    // Número da execução (ignorável)

        token = strtok(NULL, " ");      // idpops de origem
        results[i][0] = atoi(token);

        token = strtok(NULL, " ");      // idpops de destino
        results[i][1] = atoi(token);

        token = strtok(NULL, " \r\n");  // idpops de parada
        results[i][2] = atoi(token);

        results[i][3] = shortest_path_with_stop(adjacency_list, n_vrtx, results[i][0], results[i][1], results[i][2]);
    }

    // Printa os resultados
    for (int i=0; i<n_searches; i++){
        printf("Comprimento do caminho entre %d e %d parando em %d: %d", results[i][0], results[i][1], results[i][2], results[i][3]);

        if (results[i][3] != -1)
            printf(" Mbps");
        
        printf("\n");
    }
    
    // Libera memória, fecha arquivos
    free_graph(adjacency_list, n_vrtx);

    fclose(fptr_pops);
    fclose(fptr_conn);
}


// Propósito: Calcular o comprimento do caminho mínimo em Mbps entre dois pops passando pela parada
// Retorno: O comprimento do caminho em Mbps, ou -1 caso não exista
int shortest_path_with_stop(const Vertex* adjacency_list, int n_vrtx, int idpops_source, int idpops_sink, int idpops_stop){

    int source = find_index(adjacency_list, n_vrtx, idpops_source);
    int sink = find_index(adjacency_list, n_vrtx, idpops_sink);
    int stop = find_index(adjacency_list, n_vrtx, idpops_stop);

    if (source == -1 || sink == -1 || stop == -1)
        return -1;

    int dist[n_vrtx];

    dijkstra(adjacency_list, n_vrtx, source, dist);
    int dist_to_stop = dist[stop];

    dijkstra(adjacency_list, n_vrtx, stop, dist);
    int dist_from_stop = dist[sink];

    if (dist_to_stop == NULL_INT || dist_from_stop == NULL_INT)
        return -1;

    return dist_to_stop + dist_from_stop;
}


// Propósito: Calcular a menor distância em Mbps da origem até cada vértice
// Ponteiros: 
//      dist: Volta com a menor distância da origem até cada vértice (NULL_INT para os inalcançáveis)
void dijkstra(const Vertex* adjacency_list, int n_vrtx, int source, int* dist){

    int done[n_vrtx];

    for (int i = 0; i < n_vrtx; i++){
        dist[i] = NULL_INT;
        done[i] = 0;
    }

    dist[source] = 0;

    for (int step = 0; step < n_vrtx; step++){

        // Vértice ainda não finalizado com a menor distância
        int u = -1;

        for (int i = 0; i < n_vrtx; i++){
            if (!done[i] && dist[i] != NULL_INT && (u == -1 || dist[i] < dist[u]))
                u = i;
        }

        if (u == -1)
            break;

        done[u] = 1;

        Edge* edge = adjacency_list[u].edges_begin;

        while (edge != NULL){
            int v = find_index(adjacency_list, n_vrtx, edge->idpops_conn);
            int speed = edge_speed_mbps(edge);

            if (speed != NULL_INT && (dist[v] == NULL_INT || dist[u] + speed < dist[v]))
                dist[v] = dist[u] + speed;

            edge = edge->next;
        }
    }
}