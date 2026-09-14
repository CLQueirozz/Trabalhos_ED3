//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#ifndef FIL_H
#define FIL_H

#include "utils.h"
#include "reg.h"
#include "header.h"

enum FIELD{
    IDPOPS = 1,
    IDPOPSCONN = 2,
    SPEED = 3,
    UNIT = 4
};

typedef struct{
    enum FIELD field;    // Campo do filtro
    int value;           // Valor procurado
}Condition;

typedef struct{
    int m_conditions;       // Quantidade de condições que estarao no filtro
    Condition* conditions;  // Conjunto de condições
}Filter;


static const char IDPOPS_str[8] = "idPoPs";
static const char IDPOPSCONN_str[18] = "idPoPsConectado";
static const char SPEED_str[13] = "velocidade";
static const char UNIT_str[16] = "unidadeMedida";


int field_value_to_condition(Condition* condition, const char* field, const char* value);
int build_filter(Filter* filter, char* command);
int reg_matches_filter(const Filter* filter, const Reg* reg);
void print_condition(const Condition* condition);
void print_filter(const Filter* filter);
void free_filters(Filter* filters, const int n_filters);
int apply_update(const Filter* update, Reg* reg);

#endif
