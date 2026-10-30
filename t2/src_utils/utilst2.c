//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "utilst2.h"


// Imprime erros para debug
int return_error(const int error_code, const char* function_name, const int error_place){

    if (DEBUG >= ERROR){
        switch (error_code){

            case MEMORY_ERROR: 
                printf("Alocacao de memoria falhou!!!"); break;

            case POPS_FILE_ERROR: 
                printf("Arquivo pops invalido!!!"); break;

            case INDEX_FILE_ERROR: 
                printf("Arquivo index invalido!!!"); break;

            case INCONSISTENT_POPS_ERROR: 
                printf("Arquivo pops inconsistente!!!"); break;

            case INCONSISTENT_INDEX_ERROR: 
                printf("Arquivo index inconsistente!!!"); break;

            case USER_ERROR:
                printf("Usuário digitou algo errado!!!"); break;

            default: 
                printf("Algo deu errado!!!"); break;
        
        }

        printf(" (%s <%d>)\n", function_name, error_place);
    }

    return error_code;
}

// Encerra a execução e imprime uma mensagem de erro
void exit_with_error(FILE* fptr1, FILE* fptr2, int place){

    if (DEBUG >= ERROR)
        printf("<%d> ", place);
        
    printf("Falha no processamento do arquivo.\n");
    if (fptr1 != NULL) fclose(fptr1);
    if (fptr2 != NULL) fclose(fptr2);
    exit(0);
}


/*
 * Você não precisa entender o código dessa função.
 *
 * Use essa função para comparação no run.codes.
 * Lembre-se de ter fechado (fclose) o arquivo anteriormente.
 *
 * Ela vai abrir de novo para leitura e depois fechar
 * (você não vai perder pontos por isso se usar ela).
*/

 
void BinarioNaTela(char *arquivo) {
    FILE *fs;
    if (arquivo == NULL || !(fs = fopen(arquivo, "rb"))) {
        fprintf(stderr,
                "ERRO AO ESCREVER O BINARIO NA TELA (função binarioNaTela): "
                "não foi possível abrir o arquivo que me passou para leitura. "
                "Ele existe e você tá passando o nome certo? Você lembrou de "
                "fechar ele com fclose depois de usar?\n");
        return;
    }

    fseek(fs, 0, SEEK_END);
    size_t fl = ftell(fs);

    fseek(fs, 0, SEEK_SET);
    unsigned char *mb = (unsigned char *)malloc(fl);
    fread(mb, 1, fl, fs);

    unsigned long cs = 0;
    for (unsigned long i = 0; i < fl; i++) {
        cs += (unsigned long)mb[i];
    }

    printf("%lf\n", (cs / (double)100));

    free(mb);
    fclose(fs);
}


