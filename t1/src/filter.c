//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "filter.h"


// Converte uma unica condição do filtro "nomeCampo valorCampo" em um struct Condition
int field_value_to_condition(Condition* condition, const char* field, const char* value){

    int is_char = 0;
    int field_name_wrong = 1;
    int is_null = strcmp(value, NULO_str);

    if (strcmp(field, IDPOPS_str) == 0){
        field_name_wrong = 0;
        condition->field = IDPOPS_ByOf;
    }
    else if (strcmp(field, IDPOPSCONN_str) == 0) {
        field_name_wrong = 0;
        condition->field = IDPOPSCONN_ByOf;
    }
    else if (strcmp(field, SPEED_str) == 0) {
        field_name_wrong = 0;
        condition->field = SPEED_ByOf;
    }
    else if (strcmp(field, UNIT_str) == 0){
        field_name_wrong = 0;
        is_char = 1;
        condition->field = UNIT_ByOf;

        if (is_null == 0) condition->value = NULL_CHAR - '\0';
        else condition->value = value[1] - '\0';
    }

    if (field_name_wrong == 1) return something_went_wrong(USER_ERROR, "condition_to_condition", 10);

    if (is_char == 0){
        if (is_null == 0) condition->value = NULL_INT;
        else condition->value = atoi(value);
    }

    return OK;

}


// Converte as m1 condições do select (m1 nomeCampo1 valorCampo1 ... nomeCampo_m1 valorCampo_m1) em um struct Filter
int build_filter(Filter* filter, char* command){
    
    char *token = strtok(command, " ");
    int m_conditions = atoi(token);    // Quantas condições

    filter->conditions = malloc(m_conditions*sizeof(Condition));

    if (filter->conditions == NULL)
        return something_went_wrong(MEMORY_ERROR, "build_filter", 10);    

    filter->m_conditions = m_conditions;

    char field[20];
    char value[10];

    token = strtok(NULL, " ");  // Nome do primeiro campo
    int filter_result;
    int i = 0;

    while((token != NULL) && (i < m_conditions)){

        strcpy(field, token);

        token = strtok(NULL, " ");  // Valor do campo i
        strcpy(value, token);
        value[strcspn(value, "\r\n")] = '\0';  // Tira o \n do fgets

        filter_result = field_value_to_condition(&(filter->conditions[i]), field, value);
        if (filter_result >= ERROR) return something_went_wrong(ERROR, "build_filter", 20);

        token = strtok(NULL, " ");  // Nome do campo i+1, pode ser que não exista mais

        i++;
    }

    return OK;
}


// Verifica se um registro bate com todos as condições especificadas no filtro
int reg_matches_filter(const Filter* filter, const Reg* reg){
    int condition_field;
    int condition_value;
    for (int i = 0; i < filter->m_conditions; i++){

        condition_field = filter->conditions[i].field;
        condition_value = filter->conditions[i].value;
        
        switch (condition_field){
            case IDPOPS_ByOf:
                if (reg->idPoPs != condition_value) return NOT_MATCH;
                break;
            
            case IDPOPSCONN_ByOf:
                if (reg->idPopsConn != condition_value) return NOT_MATCH;
                break;

            case SPEED_ByOf:
                if (reg->speed != condition_value) return NOT_MATCH;
                break;

            case UNIT_ByOf:
                if (reg->unit != condition_value) return NOT_MATCH;
                break;        
        }
    }
    return MATCH;
}

// Printa uma condição de filtro (para debug)
void print_condition(const Condition* condition){
    printf("{field: %d, ", condition->field);

    if (condition->field != UNIT_ByOf) printf("value: %d}, ", condition->value);
    else printf("value: %c}, ", condition->value);
}


// Printa um filtro (para debug)
void print_filter(const Filter* filter){
    printf("{m: %d, conditions: [", filter->m_conditions);
    for (int i = 0; i < filter->m_conditions; i++) print_condition(&(filter->conditions[i]));
    printf("]}");
}


// Libera os filtros
void free_filters(Filter* filters, const int n_filters){
    for (int i = 0; i < n_filters; i++) free(filters[i].conditions);
    free(filters);
}

int apply_update(const Filter* update, Reg* reg, const int n_conditions){
    int condition_field;
    int condition_value;

    for (int i = 0; i < n_conditions; i++){
        condition_field = update->conditions[i].field;
        condition_value = update->conditions[i].value;

        switch (condition_field){
            case IDPOPS_ByOf:
                reg->idPoPs = condition_value;
                break;
            
            case IDPOPSCONN_ByOf:
                reg->idPopsConn = condition_value;
                break;

            case SPEED_ByOf:
                reg->speed = condition_value;
                break;

            case UNIT_ByOf:
                reg->unit = condition_value;
                break;        
        }
    }

    return OK;
}