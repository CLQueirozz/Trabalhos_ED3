//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "utilst3.h"

int func_num = -1;

// Propósito: Imprimir erros comuns para debug
// Retorno: Algum enum CODES (*ERROR)
int return_with_error(int error_code, const char* function_name, int error_place){

    if (DEBUG >= ERROR){
        switch (error_code){

            case MEMORY_ERROR: 
                printf("Alocacao de memoria falhou!!!"); break;

            case POPS_FILE_ERROR: 
                printf("Arquivo pops invalido!!!"); break;

            case CONN_FILE_ERROR: 
                printf("Arquivo conn invalido!!!"); break;

            case INCONSISTENT_POPS_ERROR: 
                printf("Arquivo pops inconsistente!!!"); break;

            case INCONSISTENT_CONN_ERROR: 
                printf("Arquivo conn inconsistente!!!"); break;

            case USER_ERROR:
                printf("Usuário digitou algo errado!!!"); break;

            default: 
                printf("Algo deu errado!!!"); break;
        
        }

        printf(" (%s <%d>)\n", function_name, error_place);
    }

    return error_code;
}


// Propósito:
//      Imprimir a mensagem de erro padronizada correspondente a variavel global func_num
//      Encerrar a execução antecipadamente
void exit_with_error(FILE* fptr1, FILE* fptr2, int place){

    if (DEBUG >= ERROR)
        printf("<%d> ", place);
    
    if (func_num < 17)
        printf("Falha no processamento do arquivo.\n");

    else 
        printf("Falha na execução da funcionalidade.\n");

    if (fptr1 != NULL) fclose(fptr1);
    if (fptr2 != NULL) fclose(fptr2);
    
    exit(0);
}


// Propósito: Comparar dois campos inteiros, marcando nulos como inferior
// Retorno: 1 se a > b OU apenas b nulo, -1 se a < b OU apenas a nulo, 0 se a == b
int int_field_cmp(const int a, const int b){
    if (a == NULL_INT)
        return b == NULL_INT ? 0 : -1;

    if (b == NULL_INT || a > b)
        return 1;

    else if (a < b)
        return -1;
    
    else
        return 0;
}


// Propósito: Comparar dois campos chars, marcando nulos como inferior
// Retorno: 1 se a > b OU apenas b nulo, -1 se a < b OU apenas a nulo, 0 se a == b
int char_field_cmp(const char a, char b){
    if (a == NULL_CHAR)
        return b == NULL_CHAR ? 0 : -1;
    
    if (b == NULL_CHAR)
        return 1;

    return int_field_cmp((int)a, (int)b);
}


// Propósito: Comparar dois campos strings, marcando nulos como inferior
// Retorno: 1 se a > b OU apenas b nulo, -1 se a < b OU apenas a nulo, 0 se a == b
int str_field_cmp(const char* a, const char* b){
    if (a[0] == NULL_CHAR || a[0] == '\0')
        return (b[0] == NULL_CHAR || b[0] == '\0') ? 0 : -1;

    if (b[0] == NULL_CHAR || b[0] == '\0')
        return 1;

    return strcmp(a, b);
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

