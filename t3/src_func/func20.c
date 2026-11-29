//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "func20.h"

// Func grafos 4 (achar distância minima, fazendo uma parada obrigatória)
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
    int true_len = 0; // Quantas posições da lista de adjacência realmente vão ficar preenchidas

    if (build_graph(adjacency_list, &true_len, fptr_pops, fptr_conn) >= ERROR){
        free_graph(adjacency_list, true_len);
        exit_with_error(fptr_pops, fptr_conn, 20);
    }

    int results[n_searches][4];

    for (int i=0; i<n_searches; i++){
        char buffer[31];
        fgets(buffer, 29, stdin);

        token = strtok(buffer, " ");    // idpops de origem
        results[i][0] = atoi(token);

        token = strtok(NULL, " ");      // idpops de destino
        results[i][1] = atoi(token);

        token = strtok(NULL, " \r\n");  // idpops de parada
        results[i][2] = atoi(token);

        // Calcular distância minima ...
        // results[i][3] = ?
    }

    // Printa os resultados
    for (int i=0; i<n_searches; i++){
        printf("Comprimento do caminho entre %d e %d parando em %d: %d", results[i][0], results[i][1], results[i][2], results[i][3]);

        // Só podia ser coisa de ICMC calcular que uma distância é soma de velocidades ao longo do caminho ...
        // Deve estar faltando Volume 1 do Tipler e do Moyses na biblioteca deles, coitados ...

        if (results[i][3] != -1)
            printf(" Mbps");
        
        printf("\n");
    }
    
    // Libera memória, fecha arquivos
    free_graph(adjacency_list, true_len);

    fclose(fptr_pops);
    fclose(fptr_conn);
}
