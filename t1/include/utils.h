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


enum BYTE_OFFSETS {
    REM_ByOf = 0,
    STACK_ByOf = 1,
    IDPOPS_ByOf = 5,
    IDPOPSCONN_ByOf = 9,
    SPEED_ByOf = 13,
    UNIT_ByOf = 17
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
    VARIABLE_ERROR = 34,        // Variável recebida em uma função estava corrompida
    USER_ERROR = 35,            // Usuário digitou alguma coisa errado
    FEOF_ERROR = 36,            // Estamos no fim do arquivo

    SHOW_FEW = 100,              // Rodar printfs de debug básicos
    SHOW_ALL = 101,              // Rodar todos printfs de debug
};

#define DEBUG ERROR

static const char NULO_str[6] = "NULO";

static const int NULL_INT = -1;
static const char NULL_CHAR = '$';


int something_went_wrong(const int error_code, const char* function_name, const int error_place);
void BinarioNaTela(char *arquivo);
void ScanQuoteString(char *str);

#endif
