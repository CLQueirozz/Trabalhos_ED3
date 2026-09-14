//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "rrn.h"

// Empilha um rrn na pilha de removidos
int stack_rrn(const int rrn, Header *header, FILE* fptr){
  if (fptr == NULL) 
        return exit_with_error(FILE_ERROR, "stack_rrn", 1);
      
    fseek(fptr, HEADER_SIZE + rrn*REG_SIZE, SEEK_SET);  // Pula para o RRN desejado
    Reg reg; 
    int reg_result = read_reg(&reg, 1, fptr);

    if (reg_result >= ERROR)
        return exit_with_error(ERROR, "stack_rrn", 2);
        
    if (reg_result == OK_EMPTY) 
        return OK_EMPTY; // Ignora registros deletados
    
    if (reg_result == OK){
        reg.stack = header->stack;
        reg.rem = '1';
        fseek(fptr, -1*REG_SIZE, SEEK_CUR);
        write_reg_metadata(&reg, fptr);

        header->stack = rrn;
        header->removed_count++;
    }
    
    return OK;
}

// Desempilha um rrn da pilha de removidos
int unstack_rrn(const int RRN, Header *header, FILE* fptr) {
    if (fptr == NULL) 
        return exit_with_error(FILE_ERROR, "unstack_rrn", 1);

    fseek(fptr, HEADER_SIZE + RRN*REG_SIZE, SEEK_SET);  

    Reg reg; 
    int reg_result = read_reg(&reg, 0, fptr);

    if (reg_result >= ERROR)
        return exit_with_error(ERROR, "unstack_rrn", 2);
        
    if (reg_result == OK && reg.rem == '1'){
        header->stack = reg.stack;
        header->removed_count--;   
        return OK;
    }
    
    else return exit_with_error(ERROR, "unstack_rrn", 3); // Registro não está removido 

}

