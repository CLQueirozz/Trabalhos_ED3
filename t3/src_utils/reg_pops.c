//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "reg_pops.h"


// Escreve registro do arquivo pops em disco 
// O fptr_pops tem que vir apontando para o primeiro byte do registro que será escrito no arquivo pops
// O fptr_pops volta apontando para o primeiro byte do sucessor do registro que foi escrito no arquivo pops
int write_reg_pops(const RegPops* rp, FILE* fptr_pops){

    if (fptr_pops == NULL)
        return return_with_error(POPS_FILE_ERROR, "write_reg_pops", 1);

    fwrite(&(rp->rem), CHAR_SIZE, 1, fptr_pops);
    fwrite(&(rp->reg_size), INT_SIZE, 1, fptr_pops);
    fwrite(&(rp->stack), LONG_INT_SIZE, 1, fptr_pops);
    fwrite(&(rp->idpops), INT_SIZE, 1, fptr_pops);
    fwrite(&(rp->country_abv), 2*CHAR_SIZE, 1, fptr_pops);
    fwrite(&(rp->name_pops), (strlen(rp->name_pops))*CHAR_SIZE, 1, fptr_pops);
    fwrite(&SEP, CHAR_SIZE, 1, fptr_pops);
    fwrite(&(rp->name_country), (strlen(rp->name_country))*CHAR_SIZE, 1, fptr_pops);
    fwrite(&SEP, CHAR_SIZE, 1, fptr_pops);

    // Preenche o lixo com $
    int trash_size = rp->reg_size - (SMALLEST_REG_SIZE_POPS + strlen(rp->name_pops) + strlen(rp->name_country));

    for (int i = 0; i < trash_size; i++)
        fwrite(&NULL_CHAR, CHAR_SIZE, 1, fptr_pops);

    return OK;
}


// Lê registro do arquivo pops do disco
// O fptr_pops tem que vir apontando para o primeiro byte do registro que será lido do arquivo pops
// O fptr_pops volta apontando para o primeiro byte do sucessor do registro que foi lido do arquivo pops
int read_reg_pops(RegPops* rp, FILE* fptr_pops){

    if (fptr_pops == NULL)
        return return_with_error(POPS_FILE_ERROR, "read_reg_pops", 1);

    size_t count = fread(&(rp->rem), CHAR_SIZE, 1, fptr_pops);

    if (count == 0)
        return EOF_BIN;

    fread(&(rp->reg_size), INT_SIZE, 1, fptr_pops);
    fread(&(rp->stack), LONG_INT_SIZE, 1, fptr_pops);

    // Se está removido retorna com flag de vazio
    if (rp->rem == '1'){
        int jump = rp->reg_size - (INT_SIZE + CHAR_SIZE + LONG_INT_SIZE);
        fseek(fptr_pops, jump, SEEK_CUR);    // Pula para o primeiro byte do próximo registro
        return OK_EMPTY;
    }

    fread(&(rp->idpops), INT_SIZE, 1, fptr_pops);
    fread(&(rp->country_abv), 2*CHAR_SIZE, 1, fptr_pops);
    rp->country_abv[2] = '\0';

    int rest_of_reg_pops_len = rp->reg_size - (2*INT_SIZE + LONG_INT_SIZE+ 3*CHAR_SIZE);
    char buffer[150];

    if ((rest_of_reg_pops_len < 0) || (rest_of_reg_pops_len >= (int)sizeof(buffer)))
        return return_with_error(ERROR, "read_reg_pops", 2);
    
    size_t bytes_read = fread(buffer, 1, rest_of_reg_pops_len, fptr_pops);
    
    if (bytes_read != (size_t)rest_of_reg_pops_len) {
        return return_with_error(ERROR, "read_reg_pops", 3);
    }
    
    buffer[bytes_read] = '\0';

    char delimiter[2] = {SEP, '\0'};
    char* ptr = buffer;
    char* token;

    token = strsep(&ptr, delimiter);
    strcpy(rp->name_pops, token);

    token = strsep(&ptr, delimiter);
    strcpy(rp->name_country, token);

    return OK;
}


// Printa o registro pops para tela
void print_reg_pops(const RegPops* rp, char end_of_line){

    if (rp->idpops == NULL_INT) printf("%s ", NULO_str);
    else printf("%d ", rp->idpops);

    if (rp->name_pops[0] == '\0') printf("%s ", NULO_str);
    else printf("%s ", rp->name_pops);

    if (rp->name_country[0] == '\0') printf("%s ", NULO_str);
    else printf("%s ", rp->name_country);

    if (rp->country_abv[0] == NULL_CHAR) printf("%s", NULO_str);
    else printf("%.2s", rp->country_abv);

    if (end_of_line != '\0')
        printf("%c", end_of_line);

}


// Compara dois reg_pops, apenas em um critério, para usar na cmp_regpops
int cmp_regpops_field(const RegPops* rp1, const RegPops* rp2, const int criterion){

    switch (criterion){
        case IDPOPS:
            return int_field_cmp(rp1->idpops, rp2->idpops);

        case COUNTRYABV:
            return str_field_cmp(rp1->country_abv, rp2->country_abv);

        case NAMECOUNTRY:
            return str_field_cmp(rp1->name_country, rp2->name_country);

        case NAMEPOPS:
            return str_field_cmp(rp1->name_pops, rp2->name_pops);
    }
    return return_with_error(ERROR, "cmp_regpops_field", 0);
}


// Compara dois reg_pops, seguindo varios critérios, para usar no qsort
int cmp_regpops(const void *a, const void *b) {

    const RegPopsCmp rpc1 = *(const RegPopsCmp *)a;
    const RegPopsCmp rpc2 = *(const RegPopsCmp *)b;
    
    int result;
    int len = rpc1.criteria_array_len;

    for (int i=0; i<len; i++){
        int criterion = rpc1.criteria_array[i];
        result = cmp_regpops_field(&rpc1.rp, &rpc2.rp, criterion);

        if (result != 0)
            return result;
    }

    return result;
}


// Ordena um array de regpops de acordo com os criterios estabelidos
int sort_reg_pops_array(RegPops* rp_array, int rp_array_len, int* criteria_array, int criteria_array_len){

    RegPopsCmp* rpc_array = (RegPopsCmp*) malloc(rp_array_len*sizeof(RegPopsCmp));

    if (rpc_array == NULL)
        return return_with_error(MEMORY_ERROR, "sort_reg_pops", 0);

    for (int i=0; i<rp_array_len; i++){
        rpc_array[i].rp = rp_array[i];
        rpc_array[i].criteria_array = criteria_array;
        rpc_array[i].criteria_array_len = criteria_array_len;
    }

    qsort(
        rpc_array,
        (size_t) rp_array_len,
        sizeof(RegPopsCmp),
        cmp_regpops
    );

    for (int i=0; i<rp_array_len; i++){
        rp_array[i] = rpc_array[i].rp;
    }

    free(rpc_array);

    return OK;
}

// Avança a leitura do arquivo pops até vir um registro não removido
int next_pops(RegPops* rp, FILE* fptr_pops){
    int r;
    do { r = read_reg_pops(rp, fptr_pops); } while (r == OK_EMPTY);
    return r;
}

