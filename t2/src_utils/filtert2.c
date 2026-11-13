//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "filtert2.h"

// Converte uma unica condição do filtro "nomeCampo valorCampo" em um struct Condition
void field_value_to_condition(Condition* condition, const char* field, char* value){

    if (strcmp(field, IDPOPS_str) == 0){
        condition->field = IDPOPS;
        if (value[0] == '\0') condition->value_i = NULL_INT;
        else condition->value_i = atoi(value);
    }
    
    if (strcmp(field, COUNTRYABV_str) == 0){
        condition->field = COUNTRYABV;
        if (value[0] == '\0') strcpy(condition->value_s, NULL_COUNTRYABV);
        else strcpy(condition->value_s, value);
    }
    
    if (strcmp(field, NAMECOUNTRY_str) == 0){
        strcpy(condition->value_s, value);
        condition->field = NAMECOUNTRY;
    }

    if (strcmp(field, NAMEPOPS_str) == 0){
        strcpy(condition->value_s, value);
        condition->field = NAMEPOPS;
    }

    return;

}


// Converte as m1 condições do WHERE (m1 nomeCampo_1 valorCampo_1 ... nomeCampo_m1 valorCampo_m1) em um struct Filter
int build_filter_from_stdin(Filter* filter){

    char buffer[200];
    if (fgets(buffer, 198, stdin) == NULL)
        return return_with_error(ERROR, "build_filter_from_stdin", 1);
    
    char *token = strtok(buffer, " ");
    int m_conditions = atoi(token);    // Quantas condições estão estipuladas no filtro

    filter->conditions = malloc(m_conditions*sizeof(Condition));

    if (filter->conditions == NULL)
        return return_with_error(MEMORY_ERROR, "build_filter_from_stdin", 2);    

    filter->m_conditions = m_conditions;
    filter->has_id = 0;

    char field[20];
    char value[50];
    char temp[50];

    for(int i = 0; i < m_conditions; i++){
        scan_quote_string(NULL, temp); // Nome do campo i
        strcpy(field, temp);

        scan_quote_string(NULL, temp);  // Valor do campo i
        strcpy(value, temp);

        field_value_to_condition(&(filter->conditions[i]), field, value);

        // idPoPs faz parte do filtro
        if (filter->conditions[i].field == IDPOPS) 
            filter->has_id = 1;
    }

    return OK;
}


// Verifica se um registro bate com todas as condições especificadas no filtro
int reg_pops_matches_filter(const Filter* filter, const RegPoPs* rp){

    for (int i = 0; i < filter->m_conditions; i++){

        Condition cond = filter->conditions[i];
        int condition_field = cond.field;
        
        switch (condition_field){
            case IDPOPS:
                if (rp->idPoPs != cond.value_i) 
                    return NOT_MATCH;
                break;
            
            case COUNTRYABV:
                if (strcmp(rp->countryAbv, cond.value_s) != 0) 
                    return NOT_MATCH;
                break;

            case NAMECOUNTRY:
                if (strcmp(rp->nameCountry, cond.value_s) != 0) 
                    return NOT_MATCH;
                break;

            case NAMEPOPS:
                if (strcmp(rp->namePoPs, cond.value_s) != 0) 
                    return NOT_MATCH;
                break;     
        }
    }
    return MATCH;
}


// Libera os filtros
void free_filters(Filter* filters, const int n_filters){
    for (int i = 0; i < n_filters; i++) 
        free(filters[i].conditions);
    free(filters);
}


// Atualiza o registro em memoria de acordo com o que estiver no Filter
void build_reg_pops_from_update(const Filter* updates, RegPoPs* rp){

    for (int i = 0; i < updates->m_conditions; i++){

        Condition cond = updates->conditions[i];
        int condition_field = cond.field;

        switch (condition_field){
            case IDPOPS:
                rp->idPoPs = cond.value_i;
                break;
            
            case COUNTRYABV:
                strcpy(rp->countryAbv, cond.value_s);
                break;

            case NAMECOUNTRY:
                strcpy(rp->nameCountry, cond.value_s);
                break;

            case NAMEPOPS:
                strcpy(rp->namePoPs, cond.value_s);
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

