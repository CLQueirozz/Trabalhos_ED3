//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "filtert2.h"


// Converte uma unica condição do filtro "nomeCampo valorCampo" em um struct Condition
void field_value_to_condition(Condition* condition, const char* field, char* value){

    int ignore = 0;
    int is_null = strcmp(value, NULO_str);

    if (strcmp(field, IDPOPS_str) == 0){
        condition->field = IDPOPS;
        if (is_null == 0) condition->value_i = NULL_INT;
        else condition->value_i = atoi(value);
        ignore = 1;
    }

    if (is_null != 0) value++;  // Se não é nulo, pule a aspas duplas
    
    if (strcmp(field, COUNTRYABV_str) == 0){
        condition->field = COUNTRYABV;
        if (is_null == 0) strcpy(condition->value_s, NULL_COUNTRYABV);
        else strncpy(condition->value_s, value, 2);
        condition->value_s[2] = '\0';
        ignore = 1;
    }
    
    if (strcmp(field, NAMECOUNTRY_str) == 0)
        condition->field = NAMECOUNTRY;

    if (strcmp(field, NAMEPOPS_str) == 0){
        condition->field = NAMEPOPS;
    }

    if (ignore == 0){
        if (is_null == 0) condition->value_s[0] = '\0';
        else {
            int str_size = strcspn(value, DOUBLE_QUOTE);
            strncpy(condition->value_s, value, str_size);
            condition->value_s[str_size] = '\0';
        }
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
    filter->has_id = 0;

    char field[20];
    char value[50];

    token = strtok(NULL, " ");  // Nome do campo 0
    int filter_result;
    int i = 0;

    while((token != NULL) && (i < m_conditions)){

        strcpy(field, token);

        token = strtok(NULL, " \n\r");  // Valor do campo i

        strcpy(value, token);

        // Se o valorcampo tinha espaço, pega o resto
        if (token[0] == '"' && token[strlen(token)-1] != '"'){
            char* rest = strtok(NULL, "\"");
            strcat(value, " ");
            strcat(value, rest);
            strcat(value, "\"");
        }

        field_value_to_condition(&(filter->conditions[i]), field, value);

        if (filter->conditions[i].field == IDPOPS) filter->has_id = 1;

        token = strtok(NULL, " ");  // Nome do campo i+1 (pode ser que não exista mais)

        i++;
    }

    return OK;
}


// Verifica se um registro bate com todas as condições especificadas no filtro
int reg_pops_matches_filter(const Filter* filter, const RegPoPs* rp){
    int condition_field;
    for (int i = 0; i < filter->m_conditions; i++){

        condition_field = filter->conditions[i].field;
        
        switch (condition_field){
            case IDPOPS:
                if (rp->idPoPs != filter->conditions[i].value_i) 
                    return NOT_MATCH;
                break;
            
            case COUNTRYABV:
                if (strcmp(rp->countryAbv, filter->conditions[i].value_s) != 0) 
                    return NOT_MATCH;
                break;

            case NAMECOUNTRY:
                if (strcmp(rp->nameCountry, filter->conditions[i].value_s) != 0) 
                    return NOT_MATCH;
                break;

            case NAMEPOPS:
                if (strcmp(rp->namePoPs, filter->conditions[i].value_s) != 0) 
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
void build_reg_pops_from_update(const Filter* updates, RegPoPs* rp){
    int condition_field;

    for (int i = 0; i < updates->m_conditions; i++){
        condition_field = updates->conditions[i].field;

        switch (condition_field){
            case IDPOPS:
                rp->idPoPs = updates->conditions[i].value_i;
                break;
            
            case COUNTRYABV:
                strcpy(rp->countryAbv, updates->conditions[i].value_s);
                break;

            case NAMECOUNTRY:
                strcpy(rp->nameCountry, updates->conditions[i].value_s);
                break;

            case NAMEPOPS:
                strcpy(rp->namePoPs, updates->conditions[i].value_s);
                break;     
        }
    }

    rp->regSize = SMALLEST_REG_SIZE_POPS + strlen(rp->nameCountry) + strlen(rp->namePoPs);
}


// Retorna o idPoPs de um filtro
int get_filter_id_pops(const Filter* filter){
    
    for (int i = 0; i < filter->m_conditions; i++){
        if (filter->conditions[i].field == IDPOPS)
            return filter->conditions[i].value_i;
    }

    return OK_EMPTY;
}

