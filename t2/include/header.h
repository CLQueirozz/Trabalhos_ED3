//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#ifndef HDR_H
#define HDR_H

#include "utils.h"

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


HeaderPoPs create_header_pops(const char status);
HeaderIndex create_header_index(const char status);
int write_header_pops(const HeaderPoPs* header_pops, FILE* fptr_pops);
int write_header_index(const HeaderIndex* header_index, FILE* fptr_index);
int read_header_pops(HeaderPoPs* header_pops, FILE* fptr_pops);
int read_header_index(HeaderIndex* header_index, FILE* fptr_index);
int set_inconsistent_status_pops(HeaderPoPs* header_pops, FILE* fptr_data);
int set_inconsistent_status_index(HeaderIndex* header_index, FILE* fptr_index);

#endif