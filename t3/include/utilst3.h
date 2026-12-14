//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#ifndef UTL_H
#define UTL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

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
    MATCH = 21,                     // O regpops e o regconn tem o mesmo idpops
    NOT_MATCH = 22,                 // O regpops e o regconn não tem o mesmo idpops
    EOF_CONN = 23,                  // Fim do arquivo conn
    EOF_POPS = 24,                  // Fim do arquivo pops

    ERROR = 30,                     // Erro genérico
    MEMORY_ERROR = 31,              // Erro ao alocar memória
    POPS_FILE_ERROR = 32,           // Erro ao abrir/ler do arquivo pops
    CONN_FILE_ERROR = 33,           // Erro ao abrir/ler do arquivo conn
    INCONSISTENT_POPS_ERROR = 34,   // Arquivo pops inconsistente
    INCONSISTENT_CONN_ERROR = 35,   // Arquivo conn inconsistente
    USER_ERROR = 36                 // Usuário digitou alguma coisa errado

};

#define DEBUG 0

enum FIELD{
    IDPOPS = 0,
    COUNTRYABV = 1,
    NAMEPOPS = 2,
    NAMECOUNTRY = 3,
    IDPOPSCONN = 4,
    SPEED = 5,
    UNIT = 6
};

extern int func_num;

static const char IDPOPS_str[8] = "idPoPs";
static const char COUNTRYABV_str[11] = "siglaPais";
static const char NAMEPOPS_str[10] = "nomePoPs";
static const char NAMECOUNTRY_str[10] = "nomePais";
static const char IDPOPSCONN_str[18] = "idPoPsConectado";
static const char SPEED_str[13] = "velocidade";
static const char UNIT_str[16] = "unidadeMedida";
static const char* FIELD_str[] = {IDPOPS_str, COUNTRYABV_str, NAMEPOPS_str, NAMECOUNTRY_str, IDPOPSCONN_str, SPEED_str, UNIT_str};

static const char NULO_str[6] = "NULO";
static const char NO_RECORDS[25] = "Registro inexistente.\n";

static const int NULL_INT = -1;
static const char NULL_CHAR = '$';
static const char NULL_COUNTRYABV[3] = "$$";
static const char SEP = '|';

int return_with_error(const int error_code, const char* function_name, const int error_place);
void exit_with_error(FILE* fptr1, FILE* fptr2, int place);
void BinarioNaTela(char *arquivo);
void scan_quote_string(char* buffer, char* value);
int int_field_cmp(const int a,const  int b);
int char_field_cmp(const char a, const char b);
int str_field_cmp(const char* a, const char* b);

#endif