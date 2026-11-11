//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#ifndef HDR_H
#define HDR_H

#include "utilst2.h"

typedef struct{
    char status;
    long int stack;
    long int next;
    int removed_count;
    int num_pops;
}HeaderPoPs;

typedef struct{
    char status;
}HeaderIndex;


HeaderPoPs create_header_pops();
int write_header_pops(const HeaderPoPs* header_pops, FILE* fptr_pops);
int write_header_index(const HeaderIndex* header_index, FILE* fptr_index);
int read_header_pops(HeaderPoPs* header_pops, FILE* fptr_pops);
int read_header_index(HeaderIndex* header_index, FILE* fptr_index);
int initialize_pops_file(FILE** fptr_pops, char* filename_pops, HeaderPoPs* hp, char* mode);
int initialize_index_file(FILE** fptr_index, char* filename_index, HeaderIndex* hi, char* mode);


#endif