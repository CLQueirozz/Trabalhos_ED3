//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "filter.h"


// Converte uma unica condição do filtro "nomeCampo valorCampo" em um struct Condition
void field_value_to_condition(Condition* condition, const char* field, const char* value){

    int is_char = 0;
    int is_null = strcmp(value, NULO_str);

    if (strcmp(field, IDPOPS_str) == 0)
        condition->field = IDPOPS;
    
    if (strcmp(field, IDPOPSCONN_str) == 0) 
        condition->field = IDPOPSCONN;
    
    if (strcmp(field, SPEED_str) == 0)
        condition->field = SPEED;

    if (strcmp(field, UNIT_str) == 0){
        is_char = 1;
        condition->field = UNIT;

        if (is_null == 0) condition->value = NULL_CHAR - '\0';
        else condition->value = value[1] - '\0';
    }

    if (is_char == 0){
        if (is_null == 0) condition->value = NULL_INT;
        else condition->value = atoi(value);
    }
}


// Converte as m1 condições do WHERE (m1 nomeCampo_1 valorCampo_1 ... nomeCampo_m1 valorCampo_m1) em um struct Filter
int build_filter_from_stdin(Filter* filter, char* command){
    
    char *token = strtok(command, " ");
    int m_conditions = atoi(token);    // Quantas condições

    filter->conditions = malloc(m_conditions*sizeof(Condition));

    if (filter->conditions == NULL)
        return return_error(MEMORY_ERROR, "build_filter_from_stdin", 10);    

    filter->m_conditions = m_conditions;

    char field[20];
    char value[10];

    token = strtok(NULL, " ");  // Nome do campo 0
    int filter_result;
    int i = 0;

    while((token != NULL) && (i < m_conditions)){

        strcpy(field, token);

        token = strtok(NULL, " ");  // Valor do campo i
        strcpy(value, token);
        value[strcspn(value, "\r\n")] = '\0';  // Tira o \n do fgets

        field_value_to_condition(&(filter->conditions[i]), field, value);

        token = strtok(NULL, " ");  // Nome do campo i+1 (pode ser que não exista mais)

        i++;
    }

    return OK;
}


// Verifica se um registro bate com todas as condições especificadas no filtro
int reg_matches_filter(const Filter* filter, const Reg* reg){
    int condition_field;
    int condition_value;
    for (int i = 0; i < filter->m_conditions; i++){

        condition_field = filter->conditions[i].field;
        condition_value = filter->conditions[i].value;
        
        switch (condition_field){
            case IDPOPS:
                if (reg->idPoPs != condition_value) 
                    return NOT_MATCH;
                break;
            
            case IDPOPSCONN:
                if (reg->idPopsConn != condition_value) 
                    return NOT_MATCH;
                break;

            case SPEED:
                if (reg->speed != condition_value) 
                    return NOT_MATCH;
                break;

            case UNIT:
                if (reg->unit != condition_value) 
                    return NOT_MATCH;
                break;        
        }
    }
    return MATCH;
}


// Libera os filtros
void free_filters(Filter* filters, const int n_filters){
    for (int i = 0; i < n_filters; i++) free(filters[i].conditions);
    free(filters);
}


// Atualiza o registro em memoria de acordo com o que estiver no Filter
void build_reg_from_update(const Filter* update, Reg* reg){
    int condition_field;
    int condition_value;

    for (int i = 0; i < update->m_conditions; i++){
        condition_field = update->conditions[i].field;
        condition_value = update->conditions[i].value;

        switch (condition_field){
            case IDPOPS:
                reg->idPoPs = condition_value;
                break;
            
            case IDPOPSCONN:
                reg->idPopsConn = condition_value;
                break;

            case SPEED:
                reg->speed = condition_value;
                break;

            case UNIT:
                reg->unit = condition_value;
                break;        
        }
    }
}

