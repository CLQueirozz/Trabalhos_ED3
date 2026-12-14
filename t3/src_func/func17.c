//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "func17.h"

// Propósito: Montar e exibir o grafo a partir da junção de diferentes pops de acordo com o conectapops
void func17(){

    // Separa o comando em arquivoEntrada1.bin nomeCampo1 arquivoEntrada2.bin nomeCampo2
    char* token;
    
    token = strtok(NULL, " ");  // Nome do arquivo entrada bin 1 (Arquivo pops do segundo trabalho !!!)
    char filename_pops_bin[30];
    strcpy(filename_pops_bin, token);

    token = strtok(NULL, " ");  // Nome do campo 1 (ignorável, é idPoPs)

    token = strtok(NULL, " ");  // Nome do arquivo entrada bin 1 (Arquivo conn do primeiro trabalho !!!)
    char filename_conn_bin[30];
    strcpy(filename_conn_bin, token);

    token = strtok(NULL, " \n\r");  // Nome do campo 2 (ignorável, é idPoPs)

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
    int n_vrtx = 0; // Quantas posições da lista de adjacência realmente vão ficar preenchidas

    if (build_graph(adjacency_list, &n_vrtx, fptr_pops, fptr_conn) >= ERROR)
        exit_with_error(fptr_pops, fptr_conn, 20);

    print_graph(adjacency_list, n_vrtx);

    free_graph(adjacency_list, n_vrtx);

    fclose(fptr_pops);
    fclose(fptr_conn);

}