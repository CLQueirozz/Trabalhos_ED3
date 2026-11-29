//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#ifndef HDR_H
#define HDR_H

#include "utils.h"

typedef struct{
    char status;
    int stack;
    int next;
    int removed_count;
    int pair_count;
}Header;


Header create_header(const char status);
int write_header(const Header* header, FILE* fptr);
int read_header(Header* header, FILE* fptr);
int set_inconsistent_status(Header* header, FILE* fptr);

#endif