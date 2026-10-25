//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "headert2.h"

// HeaderPoPs default
HeaderPoPs create_header_pops(const char status){

    HeaderPoPs header_pops;
    header_pops.status = status;
    header_pops.next = 25;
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


// Muda o status do arquivo pops em memória e em disco para inconsistente
int set_inconsistent_status_pops(HeaderPoPs* header_pops, FILE* fptr_data){

    if (fptr_data == NULL)
        return return_error(POPS_FILE_ERROR, "set_inconsistent_status", 1);

    fseek(fptr_data, 0, SEEK_SET); // Volta para o primeiro byte do binário

    header_pops->status = '0';
    fwrite(&(header_pops->status), CHAR_SIZE, 1, fptr_data);
    
    fseek(fptr_data, HEADER_POPS_SIZE, SEEK_SET); // Pula para o primeiro byte do primeiro registro
    return OK;
}


// Muda o status do arquivo index em memória e em disco para inconsistente
int update_status_index(HeaderIndex* header_index, FILE* fptr_index){

    if (fptr_index == NULL)
        return return_error(INDEX_FILE_ERROR, "set_inconsistent_status_index", 1);

    fseek(fptr_index, 0, SEEK_SET); // Volta para o primeiro byte do binário

    if(header_index->status == '0'){
        header_index->status = '1';
    }
    if(header_index->status == '1'){
        header_index->status = '0';
    }
    
    fwrite(&(header_index->status), CHAR_SIZE, 1, fptr_index);
    return OK;
}


