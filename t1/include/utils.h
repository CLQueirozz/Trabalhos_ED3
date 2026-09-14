//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#ifndef UTL_H
#define UTL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

enum SIZES {
    REG_SIZE = 18,
    HEADER_SIZE = 17,
    INT_SIZE = 4,
    CHAR_SIZE = 1
};


enum CODES {
    OK = 10,                    // Execução funcionou
    OK_EMPTY = 11,              // Registro encontrado/lido, porém removido
    MATCH = 21,                 // Filtro bateu com o registro
    NOT_MATCH = 22,             // FIltro não bateu com o registro

    ERROR = 30,                 // Erro genérico
    MEMORY_ERROR = 31,          // Erro ao alocar memória
    FILE_ERROR = 32,            // Erro ao abrir/ler do arquivo
    INCONSISTENT_ERROR = 33,    // Arquivo inconsistente     
    USER_ERROR = 34,            // Usuário digitou alguma coisa errado

    SHOW_FEW = 100,             // Rodar printfs de debug básicos
    SHOW_ALL = 101,             // Rodar todos printfs de debug
};

#define DEBUG 0

static const char NULO_str[6] = "NULO";

static const int NULL_INT = -1;
static const char NULL_CHAR = '$';


int exit_with_error(const int error_code, const char* function_name, const int error_place);
void BinarioNaTela(char *arquivo);
void ScanQuoteString(char *str);

#endif
