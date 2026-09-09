//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#ifndef REG_H
#define REG_H

#include "utils.h"
#include "header.h"

typedef struct{
    char rem;
    int stack;
    int idPoPs;
    int idPopsConn;
    int speed;
    char unit;
}Reg;

Reg create_reg();
Reg build_reg(char buffer[200], Header header);
int write_reg(const Reg* reg, FILE* fptr);
int write_reg_metadata(const Reg* reg, FILE* fptr);
int read_reg(Reg* reg, int ignore_rem, FILE* fptr);
void print_reg(const Reg* reg);

#endif
