//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#ifndef FIL_H
#define FIL_H

#include "utilst2.h"
#include "reg_pops.h"
#include "headert2.h"

enum FIELD{
    IDPOPS = 1,
    COUNTRYABV = 2,
    NAMEPOPS = 3,
    NAMECOUNTRY = 4
};

typedef struct{
    enum FIELD field;    // Campo do filtro
    int value_i;         // Valor inteiro procurado
    char value_s[50];    // Valor string procurada
}Condition;

typedef struct{
    int m_conditions;       // Quantidade de condições que estarao no filtro
    int has_id;             // Bool pra dizer se um dos filtros é idpops
    Condition* conditions;  // Conjunto de condições
}Filter;


static const char IDPOPS_str[8] = "idPoPs";
static const char COUNTRYABV_str[11] = "siglaPais";
static const char NAMEPOPS_str[10] = "nomePoPs";
static const char NAMECOUNTRY_str[10] = "nomePais";


void field_value_to_condition(Condition* condition, const char* field, char* value);
int build_filter_from_stdin(Filter* filter, char* command);
int reg_pops_matches_filter(const Filter* filter, const RegPoPs* rp);
void free_filters(Filter* filters, const int n_filters);
void build_reg_pops_from_update(const Filter* update, RegPoPs* rp);
int get_filter_id_pops(const Filter* filter);



#endif
