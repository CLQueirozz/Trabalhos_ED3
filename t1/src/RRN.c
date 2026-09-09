#include "RRN.h"



int empilhar(FILE* fptr, int RRN) //função para empilhar
{
  if (fptr == NULL) 
        return something_went_wrong(FILE_ERROR, "empilhar", 10);

    Header header;

    if (read_header(&header, fptr) >= ERROR) 
        return something_went_wrong(ERROR, "empilhar", 20);

    if (header.status == '0') 
        return something_went_wrong(INCONSISTENT_ERROR, "empilhar", 30);
      
    fseek(fptr, HEADER_SIZE + RRN*REG_SIZE, SEEK_SET);  // Pula para o RRN desejado
    Reg reg; 
    int reg_result = read_reg(&reg, 1, fptr);

    if (reg_result >= ERROR)
        return something_went_wrong(ERROR, "empilhar", 5);
        
    if (reg_result == OK_EMPTY) 
        return something_went_wrong(OK_EMPTY, "empilhar", 5); // Ignora registros deletados
    
    if (reg_result == OK){
        switch_status(&header, fptr);
        reg.stack = header.stack;
        reg.rem = '*';
        write_reg_metadata(&reg, fptr);

        header.stack = RRN;
        header.removed_count++;
        write_header(&header, fptr);

        switch_status(&header, fptr);

        return OK; // Retorna OK
        }
    
    return OK; // Retorna erro caso não entre em nenhum if
}

int desempilhar(FILE* fptr, int RRN) //função para desempilhar
{
  if (fptr == NULL) 
        return something_went_wrong(FILE_ERROR, "desempilhar", 10);

    Header header;

    if (read_header(&header, fptr) >= ERROR) 
        return something_went_wrong(ERROR, "desempilhar", 20);

    if (header.status == '0') 
        return something_went_wrong(INCONSISTENT_ERROR, "desempilhar", 30);

    fseek(fptr, HEADER_SIZE + RRN*REG_SIZE, SEEK_SET);  // Pula para o RRN desejado

    Reg reg; 
    int reg_result = read_reg(&reg, 1, fptr);

    if (reg_result >= ERROR)
        return something_went_wrong(ERROR, "desempilhar", 5);
        
    if (reg_result == OK_EMPTY) 
        return something_went_wrong(OK_EMPTY, "desempilhar", 5); // Ignora registros deletados
    
    if (reg_result == OK)
    {
            switch_status(&header, fptr);

            header.stack = reg.stack;
            header.removed_count--;
            write_header(&header, fptr);

            switch_status(&header, fptr);

            return OK; // Retorna OK
    }
    return OK;
}

