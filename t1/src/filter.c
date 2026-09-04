//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "filter.h"


// Converte uma unica clausula do select "nomeCampo valorCampo" em um struct Filter
int select_to_filter(Filter* filter, const char* field, const char* value){

    int is_char = 0;
    int field_name_wrong = 1;
    int is_null = strcmp(value, NULO_str);

    if (strcmp(field, IDPOPS_str) == 0){
        field_name_wrong = 0;
        filter->field = IDPOPS_ByOf;
    }
    else if (strcmp(field, IDPOPSCONN_str) == 0) {
        field_name_wrong = 0;
        filter->field = IDPOPSCONN_ByOf;
    }
    else if (strcmp(field, SPEED_str) == 0) {
        field_name_wrong = 0;
        filter->field = SPEED_ByOf;
    }
    else if (strcmp(field, UNIT_str) == 0){
        field_name_wrong = 0;
        is_char = 1;
        filter->field = UNIT_ByOf;

        if (is_null == 0) filter->value = NULL_CHAR - '\0';
        else filter->value = value[1] - '\0';
    }

    if (field_name_wrong == 1) return something_went_wrong(USER_ERROR, "select_to_filter", 10);

    if (is_char == 0){
        if (is_null == 0) filter->value = NULL_INT;
        else filter->value = atoi(value);
    }

    return OK;

}


// Converte as clausulas do select (m1 nomeCampo1 valorCampo1 ... nomeCampo_m1 valorCampo_m1) em um struct Select
int build_filters(Select* select, char* command){
    
    char *token = strtok(command, " ");
    int m_fields = atoi(token);    // Quantas clausulas

    select->filters = malloc(m_fields*sizeof(Filter));

    if (select->filters == NULL)
        return something_went_wrong(MEMORY_ERROR, "build_filters", 10);    


    select->m_fields = m_fields;

    char field[20];
    char value[10];

    token = strtok(NULL, " ");  // Nome do primeiro campo
    int filter_result;
    int i = 0;

    while((token != NULL) && (i < m_fields)){

        strcpy(field, token);

        token = strtok(NULL, " ");  // Valor do campo i
        strcpy(value, token);
        value[strcspn(value, "\n")] = '\0';  // Tira o \n do fgets

        filter_result = select_to_filter(&(select->filters[i]), field, value);
        if (filter_result >= ERROR) return something_went_wrong(ERROR, "build_filters", 20);

        token = strtok(NULL, " ");  // Nome do campo i+1, pode ser que não exista mais

        i++;
    }

    return OK;
}


// Verifica se um registro bate com todos os filtros especificados no SELECT
int reg_matches_filter(const Select* filters, const Reg* reg){
    int field;
    int value;
    for (int i = 0; i < filters->m_fields; i++){

        field = filters->filters[i].field;
        value = filters->filters[i].value;
        
        /*
        printf("i: %d ======================\nRegistro: ", i);
        print_reg(reg);
        printf("Filtro: byteOffset: %d, value: %d\n\n", field, value);
        */

        
        switch (field){
            case IDPOPS_ByOf:
                if (reg->idPoPs != value) return NOT_MATCH;
                break;
            
            case IDPOPSCONN_ByOf:
                if (reg->idPopsConn != value) return NOT_MATCH;
                break;

            case SPEED_ByOf:
                if (reg->speed != value) return NOT_MATCH;
                break;

            case UNIT_ByOf:
                if (reg->unit != value) return NOT_MATCH;
                break;
                
        }

    }

    return MATCH;

}

// Libera os filtros
void free_filters(Select* filters, const int n_selects){
    for (int i = 0; i < n_selects; i++) free(filters[i].filters);
    free(filters);
}