//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#ifndef FIL_H
#define FIL_H

#include "utils.h"
#include "reg.h"
#include "header.h"

typedef struct{
    int field;    // Campo do filtro
    int value;    // Valor procurado
}Filter;

typedef struct{
    int m_fields;       // Quantidade de clausulas que estarao no select
    Filter* filters;    // Conjunto de filtros
}Select;

static const char IDPOPS_str[8] = "idPoPs";
static const char IDPOPSCONN_str[18] = "idPoPsConectado";
static const char SPEED_str[13] = "velocidade";
static const char UNIT_str[16] = "unidadeMedida";


int select_to_filter(Filter* filter, const char* field, const char* value);
int build_filters(Select* select, char* command);
int reg_matches_filter(const Select* filters, const Reg* reg);
void free_filters(Select* filters, const int n_selects);

#endif


