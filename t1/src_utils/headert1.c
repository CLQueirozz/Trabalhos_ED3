//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "headert1.h"

// Header default
Header create_header(const char status){

    Header header;
    header.status = status;
    header.next = 0;
    header.stack = -1;
    header.pair_count = 0;
    header.removed_count = 0;

    return header;
}


// Escreve header em disco
// Obs: fptr irá voltar apontando para o primeiro byte do primeiro registro!!!
int write_header(const Header* header, FILE* fptr){
    if (fptr == NULL)
        return return_error(FILE_ERROR, "write_header", 1);

    fseek(fptr, 0, SEEK_SET); // Volta para o primeiro byte do binário

    fwrite(&(header->status), CHAR_SIZE, 1, fptr);
    fwrite(&(header->stack), INT_SIZE, 1, fptr);
    fwrite(&(header->next), INT_SIZE, 1, fptr);
    fwrite(&(header->removed_count), INT_SIZE, 1, fptr);
    fwrite(&(header->pair_count), INT_SIZE, 1, fptr);

    return OK;
}


// Lê header do disco
// Obs: fptr irá voltar apontando para o primeiro byte do primeiro registro!!!
int read_header(Header* header, FILE* fptr){

    if (fptr == NULL)
        return return_error(FILE_ERROR, "read_header", 1);

    fseek(fptr, 0, SEEK_SET); // Volta para o primeiro byte do binário

    fread(&(header->status), CHAR_SIZE, 1, fptr);

    if (header->status == '0')
        return_error(INCONSISTENT_ERROR, "read_header", 2);

    fread(&(header->stack), INT_SIZE, 1, fptr);
    fread(&(header->next), INT_SIZE, 1, fptr);
    fread(&(header->removed_count), INT_SIZE, 1, fptr);
    fread(&(header->pair_count), INT_SIZE, 1, fptr);

    return OK;
}


// Muda o status do arquivo em memória e em disco para inconsistente
// Obs: fptr irá voltar apontando para o primeiro byte do primeiro registro!!!
int set_inconsistent_status(Header* header, FILE* fptr){

    if (fptr == NULL)
        return return_error(FILE_ERROR, "set_inconsistent_status", 1);

    fseek(fptr, 0, SEEK_SET); // Volta para o primeiro byte do binário

    header->status = '0';
    fwrite(&(header->status), CHAR_SIZE, 1, fptr);
    
    fseek(fptr, REG_SIZE, SEEK_SET); // Pula para o primeiro byte do primeiro registro
    return OK;
}


