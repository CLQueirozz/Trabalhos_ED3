//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#ifndef REG_H
#define REG_H

#include "utils.h"
#include "headert1.h"

typedef struct{
    char rem;
    int stack;
    int idPoPs;
    int idPopsConn;
    int speed;
    char unit;
}Reg;

int write_reg(const Reg* reg, FILE* fptr);
int write_reg_as_removed(const Reg* reg, FILE* fptr);
int read_reg(Reg* reg, int ignore_rem, FILE* fptr);
int build_reg_from_csv(char* buffer, Reg* reg);
Reg build_reg_from_stdin(char* buffer);
void print_reg(const Reg* reg);

#endif
