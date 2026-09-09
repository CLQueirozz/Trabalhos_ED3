#include "RRN.h"

int empilhar(FILE* fptr, int RRN, Header *header) //função para empilhar
{
  if (fptr == NULL) 
        return something_went_wrong(FILE_ERROR, "empilhar", 10);
      
    fseek(fptr, HEADER_SIZE + RRN*REG_SIZE, SEEK_SET);  // Pula para o RRN desejado
    Reg reg; 
    int reg_result = read_reg(&reg, 1, fptr);

    if (reg_result >= ERROR)
        return something_went_wrong(ERROR, "empilhar", 5);
        
    if (reg_result == OK_EMPTY) 
        return OK_EMPTY; // Ignora registros deletados
    
    if (reg_result == OK){
        reg.stack = header->stack;
        reg.rem = '1';
        fseek(fptr, -1*REG_SIZE, SEEK_CUR);
        write_reg_metadata(&reg, fptr);

        header->stack = RRN;
        header->removed_count++;
        header->pair_count--;
    }
    
    return OK;
}

int desempilhar(FILE* fptr, int RRN, Header *header) //função para desempilhar
{
    if (fptr == NULL) 
        return something_went_wrong(FILE_ERROR, "desempilhar", 10);

    fseek(fptr, HEADER_SIZE + RRN*REG_SIZE, SEEK_SET);  

    Reg reg; 
    int reg_result = read_reg(&reg, 0, fptr);

    if (reg_result >= ERROR)
        return something_went_wrong(ERROR, "desempilhar", 5);
        
    if (reg_result == OK && reg.rem == '1'){
        header->stack = reg.stack;
        header->removed_count--;   
        return OK;
    }
    
    else return something_went_wrong(ERROR, "desempilhar", 5); // Registro não está removido 

}

