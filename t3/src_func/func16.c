//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "func16.h"

// Propósito: Fazer a junção de diferentes pops de acordo com o conectapops
void func16(){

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

    // Abre os arquivos, lê os headers
    FILE* fptr_pops = NULL;
    HeaderPops hp;
    FILE* fptr_conn = NULL;
    HeaderConn hc;

    if (initialize_pops_file(&fptr_pops, filename_pops_bin, &hp) >= ERROR)
        exit_with_error(fptr_pops, NULL, 0);

    if (initialize_conn_file(&fptr_conn, filename_conn_bin, &hc) >= ERROR)
        exit_with_error(fptr_pops, fptr_conn, 10);

    RegPops rp;
    RegConn rc;

    int found_record = 0;

    int last_idpops = -1;
    int join_result = check_join(&rp, &rc, fptr_pops, fptr_conn, 2);

    // Itera sobre os registros dos 2 arquivos
    while ((join_result != EOF_CONN) && (join_result != EOF_POPS)){

        // Erro ao ler de um dos binarios
        if (join_result >= ERROR)
            exit_with_error(fptr_pops, fptr_conn, 30);

        // Existe conexão entre os registros
        else if (join_result == MATCH){

            // A conexão é com um idpops novo
            if (rp.idpops != last_idpops){
                
                if (last_idpops != -1)
                    printf("\n");

                print_reg_pops(&rp, ' ');
                print_reg_conn(&rc, 0);
                last_idpops = rp.idpops;
            }

            // A conexão é com o mesmo idpops de antes
            else{
                printf(" ");
                print_reg_conn(&rc, 0);
            }

            found_record = 1;

            join_result = check_join(&rp, &rc, fptr_pops, fptr_conn, 1);
        }

        // Não existe conexão entre os registros
        else if (join_result == NOT_MATCH)
            join_result = check_join(&rp, &rc, fptr_pops, fptr_conn, 0);
    }

    if (found_record == 0)
        printf("%s", NO_RECORDS); 

    else
        printf("\n");

    // Fecha arquivos
    fclose(fptr_conn);
    fclose(fptr_pops);

}