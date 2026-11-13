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
    INT_SIZE = 4,
    LONG_INT_SIZE = 8,
    CHAR_SIZE = 1,
    HEADER_POPS_SIZE = 25,
    HEADER_INDEX_SIZE = 1,
    SMALLEST_REG_SIZE_POPS = 21,
    REG_SIZE_INDEX = 12
};


enum CODES {
    OK = 0,                         // Execução funcionou
    OK_EMPTY = -1,                  // Registro encontrado/lido, porém removido
    MATCH = 21,                     // Filtro bateu com o registro
    NOT_MATCH = 22,                 // FIltro não bateu com o registro

    ERROR = 30,                     // Erro genérico
    MEMORY_ERROR = 31,              // Erro ao alocar memória
    POPS_FILE_ERROR = 32,           // Erro ao abrir/ler do arquivo pops
    INDEX_FILE_ERROR = 33,          // Erro ao abrir/ler do arquivo index
    INCONSISTENT_POPS_ERROR = 34,   // Arquivo pops inconsistente
    INCONSISTENT_INDEX_ERROR = 35,  // Arquivo index inconsistente
    USER_ERROR = 36                 // Usuário digitou alguma coisa errado

};

#define DEBUG 0

static const char NULO_str[6] = "NULO";
static const char NO_RECORDS[25] = "Registro inexistente.\n";

static const int NULL_INT = -1;
static const char NULL_CHAR = '$';
static const char NULL_STR[1] = "";
static const char NULL_COUNTRYABV[3] = "$$";
static const char SEP = '|';
static const char* DOUBLE_QUOTE = "\"";


int return_with_error(const int error_code, const char* function_name, const int error_place);
void exit_with_error(FILE* fptr1, FILE* fptr2, int place);
void BinarioNaTela(char *arquivo);
void scan_quote_string(char* buffer, char* value);


#endif
