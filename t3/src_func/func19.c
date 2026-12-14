//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "func19.h"

// Propósito: Achar fluxo máximo entre dois vértices
void func19(){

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

    int results[n_searches][3];

    for (int i=0; i<n_searches; i++){
        char buffer[31];
        fgets(buffer, 29, stdin);

        token = strtok(buffer, " ");    // Número da execução (ignorável)

        token = strtok(NULL, " ");      // idpops de origem
        results[i][0] = atoi(token);

        token = strtok(NULL, " \r\n");  // idpops de destino
        results[i][1] = atoi(token);

        if (max_flow(adjacency_list, n_vrtx, results[i][0], results[i][1], &(results[i][2])) >= ERROR){
            free_graph(adjacency_list, n_vrtx);
            exit_with_error(fptr_pops, fptr_conn, 30);
        }
    }

    // Printa os resultados
    for (int i=0; i<n_searches; i++){
        printf("Fluxo máximo entre %d e %d: %d", results[i][0], results[i][1], results[i][2]);

        if (results[i][2] != -1)
            printf(" Mbps");
        
        printf("\n");
    }
    
    // Libera memória, fecha arquivos
    free_graph(adjacency_list, n_vrtx);

    fclose(fptr_pops);
    fclose(fptr_conn);

}


// Propósito: Calcular o fluxo máximo em Mbps entre dois pops (Edmonds-Karp)
// Ponteiros: 
//      flow: Volta com o fluxo máximo em Mbps entre a origem e o destino, ou -1 caso não seja possível calcular
// Retorno: Algum enum CODES (OK, MEMORY_ERROR)
int max_flow(const Vertex* adjacency_list, int n_vrtx, int idpops_source, int idpops_sink, int* flow){

    *flow = -1;

    int source = find_index(adjacency_list, n_vrtx, idpops_source);
    int sink = find_index(adjacency_list, n_vrtx, idpops_sink);

    if (source == -1 || sink == -1 || source == sink)
        return OK;

    // Capacidade restante de cada aresta: residual[u*n_vrtx + v]
    int* residual = (int*)calloc(n_vrtx*n_vrtx, sizeof(int));

    if (residual == NULL)
        return return_with_error(MEMORY_ERROR, "max_flow", 0);

    for (int u = 0; u < n_vrtx; u++){

        Edge* edge = adjacency_list[u].edges_begin;

        while (edge != NULL){
            int v = find_index(adjacency_list, n_vrtx, edge->idpops_conn);
            int speed = edge_speed_mbps(edge);

            if (speed != NULL_INT)
                residual[u*n_vrtx + v] = speed;

            edge = edge->next;
        }
    }

    int parent[n_vrtx];
    int total_flow = 0;

    // Enquanto existir caminho com capacidade restante entre a origem e o destino
    while (find_augmenting_path(residual, n_vrtx, source, sink, parent)){

        // Menor capacidade restante do caminho
        int bottleneck = residual[parent[sink]*n_vrtx + sink];

        for (int v = sink; v != source; v = parent[v]){
            if (residual[parent[v]*n_vrtx + v] < bottleneck)
                bottleneck = residual[parent[v]*n_vrtx + v];
        }

        for (int v = sink; v != source; v = parent[v]){
            residual[parent[v]*n_vrtx + v] -= bottleneck;
            residual[v*n_vrtx + parent[v]] += bottleneck;
        }

        total_flow += bottleneck;
    }

    free(residual);

    if (total_flow > 0)
        *flow = total_flow;

    return OK;
}


// Propósito: Buscar em largura por um caminho da origem até o destino usando só arestas com capacidade restante
// Ponteiros: 
//      residual: Matriz com a capacidade restante de cada aresta (residual[u*n_vrtx + v]), não é alterada
//      parent: Volta com o vértice anterior a cada vértice alcançado (-1 para os não alcançados)
// Retorno: 1 se existe caminho da origem até o destino, 0 caso contrário
int find_augmenting_path(const int* residual, int n_vrtx, int source, int sink, int* parent){

    int queue[n_vrtx];
    int queue_begin = 0;
    int queue_end = 0;

    for (int i = 0; i < n_vrtx; i++)
        parent[i] = -1;

    parent[source] = source;
    queue[queue_end++] = source;

    while (queue_begin < queue_end){

        int u = queue[queue_begin++];

        for (int v = 0; v < n_vrtx; v++){
            if (parent[v] == -1 && residual[u*n_vrtx + v] > 0){
                parent[v] = u;
                queue[queue_end++] = v;
            }
        }
    }

    return parent[sink] != -1;
}