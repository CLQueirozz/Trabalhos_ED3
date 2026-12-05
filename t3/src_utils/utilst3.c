//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "utilst3.h"

int func_num = -1;

// Imprime erros para debug e retorna um código de erro
int return_with_error(const int error_code, const char* function_name, const int error_place){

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


// Encerra a execução e imprime a mensagem de erro padrão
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


// Se existirem, remove as aspas duplas do buffer e guarda no value
// Caso o value for NULO, ele volta como "\0"
void scan_quote_string(char* buffer, char* value){
    
    char* token = strtok(buffer, " \r\n");
    strcpy(value, token); 

    // NULO
    if (strcmp(value, NULO_str) == 0){
        value[0] = '\0';
        return;
    }

    // Se o valor tinha espaço e o strtok cortou pra fora, pega o resto até as próximas aspas duplas
    if (value[0] == '"' && token[strlen(value)-1] != '"'){
        token = strtok(NULL, "\"");
        strcat(value, " ");
        strcat(value, token);
    }

    // Pula aspas iniciais
    if (value[0] == '"'){
        char* temp = value;
        temp++;
        strcpy(value, temp);
    } 
    
    // Pula aspas finais
    if (value[strlen(value)-1] == '"')
        value[strlen(value)-1] = '\0';

    return;
}

// Compara dois inteiros, marcando nulos como superior
int int_field_cmp(const int a, const int b){
    if (a == -1)
        return b == -1 ? 0 : 1;

    if (b == -1)
        return -1;

    if (a > b)
        return 1;

    else if (a < b)
        return -1;
    
    else
        return 0;
}

// Compara dois chars, marcando nulos como superior
int char_field_cmp(const char a, char b){
    if (a == '$')
        return b == '$' ? 0 : 1;
    
    if (b == '$')
        return -1;

    return int_field_cmp((int)a, (int)b);
}

// Compara duas strings, marcando nulos como superior
int str_field_cmp(const char* a, const char* b){
    if (a[0] == '$' || a[0] == '\0')
        return (b[0] == '$' || b[0] == '\0') ? 0 : 1;

    if (b[0] == '$' || b[0] == '\0')
        return -1;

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

