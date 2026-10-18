//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "reg_index.h"


// Escreve regsitro do arquivo index em disco
int write_reg_index(const RegIndex* reg_index, FILE* fptr_index){

    if (fptr_index == NULL)
        return return_error(INDEX_FILE_ERROR, "write_reg_index", 1);
    
    fwrite(&(reg_index->idPoPs), INT_SIZE, 1, fptr_index);
    fwrite(&(reg_index->byteOffSet), LONG_INT_SIZE, 1, fptr_index);

    return OK;
}


// Lê registro do arquivo pops do disco
int read_reg_index(RegIndex* reg_index, FILE* fptr_index){

    if (fptr_index == NULL)
        return return_error(POPS_FILE_ERROR, "read_reg_pops", 1);

    fread(&(reg_index->idPoPs), INT_SIZE, 1, fptr_index);
    fread(&(reg_index->byteOffSet), LONG_INT_SIZE, 1, fptr_index);

    return OK;
}



