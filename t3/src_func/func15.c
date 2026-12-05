//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "func15.h"

// SELECT * FROM table ORDER BY ...
void func15(){

    // Separa o comando em arquivoEntrada.bin tipoArquivo arquivoOrdenado.bin n
    char* token;
    
    token = strtok(NULL, " ");  // Nome do arquivo bin
    char entry_filename_bin[30];
    strcpy(entry_filename_bin, token);

    token = strtok(NULL, " ");  // Tipo do arquivo bin
    int file_type = atoi(token);

    token = strtok(NULL, " ");  // Nome do arquivo ordenado bin
    char ordered_filename_bin[30];
    strcpy(ordered_filename_bin, token);

    token = strtok(NULL, " \r\n");  // Quantos critérios de ordenação são
    int n_criteria = atoi(token);

    int criteria[n_criteria];

    // Recebe e converte os critérios de string para int (Enum FIELD no utils!)
    for (int i = 0; i < n_criteria; i++){

        char buffer[31];
        fgets(buffer, 29, stdin);

        token = strtok(buffer, " ");    // Numero do critério de ordenação (ignoravel)
        token = strtok(NULL, " \r\n");  // Campo do critério de ordenação

        // Compara o campo recebido com os campos possíveis (vetor FIELD_str no utils!)
        for (int j=0; j<7; j++){
            if (strcmp(token, FIELD_str[j]) == 0){  
                criteria[i] = j;
                break;
            }
        }
    }

    if (file_type == 1)
        func15_conn(entry_filename_bin, ordered_filename_bin, criteria, n_criteria);
    
    if (file_type == 2)
        func15_pops(entry_filename_bin, ordered_filename_bin, criteria, n_criteria);

    BinarioNaTela(ordered_filename_bin);
}

// Funcionalidade 15 para caso o arquivo seja o do primeiro trabalho pratico (arquivo conn)
void func15_conn(char* entry_filename_bin, char* ordered_filename_bin, int* criteria, int criteria_len){

    FILE* fptr_conn = NULL;
    HeaderConn hc;

    // Abre o arquivo pra leitura e lê o header
    if (initialize_conn_file(&fptr_conn, entry_filename_bin, &hc) >= ERROR)
        exit_with_error(fptr_conn, NULL, 0);

    // Array para guardar todos os registros em memória
    RegConn* rc_array = (RegConn*)malloc(hc.pair_count*sizeof(RegConn));

    if (rc_array == NULL)
        exit_with_error(fptr_conn, NULL, 10);

    // Percorre o arquivo pops, lendo os registros pro vetor
    for (int i=0; i<hc.pair_count; i++){
        int result = read_reg_conn(&(rc_array[i]), fptr_conn);

        if (result >= ERROR)
            exit_with_error(fptr_conn, NULL, 20);

        if (result == OK_EMPTY) // Registro removido, não deixa o cursor i avançar
            i--;
    }

    // Ordena o array de regpops seguindo os critérios
    if (sort_reg_conn_array(rc_array, hc.pair_count, criteria, criteria_len) >= ERROR)
        exit_with_error(fptr_conn, NULL, 21);

    // Abre o arquivo ordenado para escrita
    FILE* fptr_ordered_conn = fopen(ordered_filename_bin, "wb");
    if (fptr_ordered_conn == NULL)
        exit_with_error(fptr_conn, fptr_ordered_conn, 30);

    // O arquivo ordenado não tem registros removidos
    hc.stack = -1;
    hc.next = hc.pair_count;
    hc.removed_count = 0;

    // Escreve o header como inconsistente no arquivo ordenado
    hc.status = '0';
    if (write_header_conn(&hc, fptr_ordered_conn) >= ERROR)
        exit_with_error(fptr_conn, fptr_ordered_conn, 40);

    // Escreve os registros no arquivo ordenado
    for (int i=0; i<hc.pair_count; i++){
        if (write_reg_conn(&(rc_array[i]), fptr_ordered_conn) >= ERROR)
            exit_with_error(fptr_conn, fptr_ordered_conn, 50);
    }

    // Escreve o header como consistente no arquivo ordenado
    hc.status = '1';
    if (write_header_conn(&hc, fptr_ordered_conn) >= ERROR)
        exit_with_error(fptr_conn, fptr_ordered_conn, 60);

    // Libera memória, fecha arquivos
    fclose(fptr_ordered_conn);
    fclose(fptr_conn);
    free(rc_array);
}


// Funcionalidade 15 para caso o arquivo seja o do segundo trabalho pratico (arquivo pops)
void func15_pops(char* entry_filename_bin, char* ordered_filename_bin, int* criteria, int criteria_len){

    FILE* fptr_pops = NULL;
    HeaderPops hp;

    // Abre o arquivo pra leitura e lê o header
    if (initialize_pops_file(&fptr_pops, entry_filename_bin, &hp) >= ERROR)
        exit_with_error(fptr_pops, NULL, 0);

    // Array para guardar todos os registros em memória
    RegPops* rp_array = (RegPops*)malloc(hp.num_pops*sizeof(RegPops));

    if (rp_array == NULL)
        exit_with_error(fptr_pops, NULL, 10);

    // Percorre o arquivo pops, lendo os registros pro vetor
    for (int i=0; i<hp.num_pops; i++){
        int result = read_reg_pops(&(rp_array[i]), fptr_pops);
        if (result >= ERROR)
            exit_with_error(fptr_pops, NULL, 20);

        if (result == OK_EMPTY) // Registro removido, não deixa o cursor i avançar
            i--;
    }

    // Ordena o array de regpops seguindo os critérios
    if (sort_reg_pops_array(rp_array, hp.num_pops, criteria, criteria_len) >= ERROR)
        exit_with_error(fptr_pops, NULL, 21);

    // Abre o arquivo ordenado para escrita
    FILE* fptr_ordered_pops = fopen(ordered_filename_bin, "wb");
    if (fptr_ordered_pops == NULL)
        exit_with_error(fptr_pops, fptr_ordered_pops, 30);

    // O arquivo ordenado não tem registros removidos
    hp.stack = -1;
    hp.next = HEADER_POPS_SIZE;
    hp.removed_count = 0;

    for (int i=0; i<hp.num_pops; i++)
        hp.next += rp_array[i].reg_size;

    // Escreve o header como inconsistente no arquivo ordenado
    hp.status = '0';
    if (write_header_pops(&hp, fptr_ordered_pops) >= ERROR)
        exit_with_error(fptr_pops, fptr_ordered_pops, 40);

    // Escreve os registros no arquivo ordenado
    for (int i=0; i<hp.num_pops; i++){
        if (write_reg_pops(&(rp_array[i]), fptr_ordered_pops) >= ERROR)
            exit_with_error(fptr_pops, fptr_ordered_pops, 50);
    }

    // Escreve o header como consistente no arquivo ordenado
    hp.status = '1';
    if (write_header_pops(&hp, fptr_ordered_pops) >= ERROR)
        exit_with_error(fptr_pops, fptr_ordered_pops, 60);

    
    // Libera memória, fecha arquivos
    fclose(fptr_ordered_pops);
    fclose(fptr_pops);
    free(rp_array);
}
