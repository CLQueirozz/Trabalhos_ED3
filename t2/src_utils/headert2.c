//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "headert2.h"

// HeaderPoPs default
HeaderPoPs create_header_pops(){

    HeaderPoPs header_pops;
    header_pops.status = '0';
    header_pops.next = HEADER_POPS_SIZE;
    header_pops.stack = -1;
    header_pops.num_pops = 0;
    header_pops.removed_count = 0;

    return header_pops;
}


// HeaderIndex default
HeaderIndex create_header_index(const char status){

    HeaderIndex header_index;
    header_index.status = status;

    return header_index;
}


// Escreve header do arquivo pops em disco
int write_header_pops(const HeaderPoPs* header_pops, FILE* fptr_pops){

    if (fptr_pops == NULL)
        return return_error(POPS_FILE_ERROR, "write_header_pops", 1);

    fseek(fptr_pops, 0, SEEK_SET); // Volta para o primeiro byte do binário

    fwrite(&(header_pops->status), CHAR_SIZE, 1, fptr_pops);
    fwrite(&(header_pops->stack), LONG_INT_SIZE, 1, fptr_pops);
    fwrite(&(header_pops->next), LONG_INT_SIZE, 1, fptr_pops);
    fwrite(&(header_pops->removed_count), INT_SIZE, 1, fptr_pops);
    fwrite(&(header_pops->num_pops), INT_SIZE, 1, fptr_pops);

    return OK;
}


// Escreve header do arquivo index em disco
int write_header_index(const HeaderIndex* header_index, FILE* fptr_index){

    if (fptr_index == NULL)
        return return_error(INDEX_FILE_ERROR, "write_header_index", 1);

    fseek(fptr_index, 0, SEEK_SET); // Volta para o primeiro byte do binário

    fwrite(&(header_index->status), CHAR_SIZE, 1, fptr_index);

    return OK;
}


// Lê header do arquivo pops do disco
int read_header_pops(HeaderPoPs* header_pops, FILE* fptr_pops){

    if (fptr_pops == NULL)
        return return_error(POPS_FILE_ERROR, "read_header_pops", 1);

    fseek(fptr_pops, 0, SEEK_SET); // Volta para o primeiro byte do binário

    fread(&(header_pops->status), CHAR_SIZE, 1, fptr_pops);

    if (header_pops->status == '0') return return_error(INCONSISTENT_POPS_ERROR, "read_header_pops", 2);

    fread(&(header_pops->stack), LONG_INT_SIZE, 1, fptr_pops);
    fread(&(header_pops->next), LONG_INT_SIZE, 1, fptr_pops);
    fread(&(header_pops->removed_count), INT_SIZE, 1, fptr_pops);
    fread(&(header_pops->num_pops), INT_SIZE, 1, fptr_pops);

    return OK;
}


// Lê header do arquivo index do disco
int read_header_index(HeaderIndex* header_index, FILE* fptr_index){

    if (fptr_index == NULL)
        return return_error(INDEX_FILE_ERROR, "read_header_index", 1);

    fseek(fptr_index, 0, SEEK_SET); // Volta para o primeiro byte do binário

    fread(&(header_index->status), CHAR_SIZE, 1, fptr_index);

    if (header_index->status == '0') return return_error(INCONSISTENT_INDEX_ERROR, "read_header_index", 2);

    return OK;
}


// Abre o arquivo pops, e se necessário lê o header e marca-o como inconsistente
int initialize_pops_file(FILE** fptr_pops, char* filename_pops, HeaderPoPs* hp, char* mode){
    
    *fptr_pops = fopen(filename_pops, mode);
    if (*fptr_pops == NULL) 
        return return_error(POPS_FILE_ERROR, "initialize_pops_file", 1);

    if ((mode[0] == 'r') && (read_header_pops(hp, *fptr_pops) >= ERROR))
        return return_error(ERROR, "initialize_pops_file", 2);

    // Se vamos modificar o arquivo (modo rb+ ou wb), marca como inconsistente
    if ((mode[0] == 'w') || (mode[2] == '+')){
        hp->status = '0';
        if (write_header_pops(hp, *fptr_pops) >= ERROR)
            return return_error(ERROR, "initialize_pops_file", 3);
    }

    return OK;
}


// Abre o arquivo de index, se necessário lê o header, e marca-o como inconsitente
int initialize_index_file(FILE** fptr_index, char* filename_index, HeaderIndex* hi, char* mode){
    
    *fptr_index = fopen(filename_index, mode);
    if (*fptr_index == NULL) 
        return return_error(INDEX_FILE_ERROR, "initialize_index_file", 1);

    if ((mode[0] == 'r') && (read_header_index(hi, *fptr_index) >= ERROR))
        return return_error(ERROR, "initialize_index_file", 2);
    
    // Sempre marcamos como inconsistente, pois no fim das funcs que usam o arq de indices, sempre vai haver escrita dos indices
    hi->status = '0';
    if (write_header_index(hi, *fptr_index) >= ERROR)
        return return_error(ERROR, "initialize_index_file", 3);

    return OK;
}




