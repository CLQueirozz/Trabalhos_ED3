//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include <header.h>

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
        return something_went_wrong(FILE_ERROR, "write_header", 1);

    // Volta para o primeiro byte do binário
    fseek(fptr, 0, SEEK_SET);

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
        return something_went_wrong(FILE_ERROR, "read_header", 1);

    // Voltar para o primeiro byte do binário
    fseek(fptr, 0, SEEK_SET);

    fread(&(header->status), CHAR_SIZE, 1, fptr);
    fread(&(header->stack), INT_SIZE, 1, fptr);
    fread(&(header->next), INT_SIZE, 1, fptr);
    fread(&(header->removed_count), INT_SIZE, 1, fptr);
    fread(&(header->pair_count), INT_SIZE, 1, fptr);

    return OK;
}



// Muda o status do arquivo em memória e em disco
// Obs: fptr irá voltar apontando para o primeiro byte do primeiro registro!!!
int switch_status(Header* header, FILE* fptr){

    if (fptr == NULL)
        return something_went_wrong(FILE_ERROR, "switch_status", 1);

    // Voltar para o primeiro byte do binário
    fseek(fptr, 0, SEEK_SET);

    if (header->status == 0){
        header->status = 1;
        fwrite(&(header->status), CHAR_SIZE, 1, fptr);
    }

    else {
        header->status = 0;
        fwrite(&(header->status), CHAR_SIZE, 1, fptr);
    }
    int jump = 4*INT_SIZE; // Pula para o próximo byte do header
    fseek(fptr, jump, SEEK_CUR);
    return OK;

}


