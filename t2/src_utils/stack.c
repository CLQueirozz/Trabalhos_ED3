//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "stack.h"

// Apaga um registro do arquivo pops, empilhando o seu byteoffset de maneira decrescente
int remove_from_pops(RegPoPs* rp, const long int byteoffset, HeaderPoPs* hp, FILE* fptr_pops){
    
    if (fptr_pops == NULL) 
        return return_error(POPS_FILE_ERROR, "unremove_from_pops", 1);

    if (hp->stack == -1){
        hp->stack = byteoffset;
        hp->num_pops--;
        hp->removed_count=1;
        rp->stack = -1;
        rp->rem = '1';
        fseek(fptr_pops, byteoffset, SEEK_SET);
        write_reg_pops_as_removed(rp, fptr_pops);
        return OK;
    }

    RegPoPs reg_cur;
    RegPoPs reg_prev = reg_cur;
    long int cursor = hp->stack;
    long int prev = -1;

    while (cursor != -1){
        fseek(fptr_pops, cursor, SEEK_SET);
        read_reg_pops(&reg_cur, fptr_pops);

        if (reg_cur.regSize < rp->regSize)
            break;

        reg_prev = reg_cur;
        prev = cursor;
        cursor = reg_cur.stack;
    }

    if (prev == -1){
        hp->stack = byteoffset;
    }
    
    else{
        reg_prev.rem = '1';
        reg_prev.stack = byteoffset;
        fseek(fptr_pops, prev, SEEK_SET);
        write_reg_pops_as_removed(&reg_prev, fptr_pops);
    }

    rp->rem = '1';
    rp->stack = cursor;
    fseek(fptr_pops, byteoffset, SEEK_SET);
    write_reg_pops_as_removed(rp, fptr_pops);

    hp->removed_count++;
    hp->num_pops--;

    return OK;
}

// Insere um novo registro ou em um byteoffset da pilha de removidos, seguindo a regra do worst fit, ou no fim do arquivo
long int insert_in_pops(RegPoPs* rp, HeaderPoPs* hp, FILE* fptr_pops) {

    if (fptr_pops == NULL) 
        return return_error(POPS_FILE_ERROR, "insert_in_pops", 1);

    // Caso pilha vazia (insere no fim do arquivo pops)
    if (hp->stack == -1){
        fseek(fptr_pops, hp->next, SEEK_SET);
        hp->next+= rp->regSize;
        hp->num_pops++;
        write_reg_pops(rp, fptr_pops);
        return -1*(hp->next - rp->regSize);
    }

    RegPoPs reg_cur;
    RegPoPs reg_prev = reg_cur;
    long int cursor = hp->stack;
    long int prev = -1;

    while (cursor != -1){
        fseek(fptr_pops, cursor, SEEK_SET);
        read_reg_pops(&reg_cur, fptr_pops);

        if (reg_cur.regSize >= rp->regSize)
            break;

        reg_prev = reg_cur;
        prev = cursor;
        cursor = reg_cur.stack;
    }

    // Caso registro novo for grande demais para todos os espaços já existentes (insere no fim do arquivo pops)
    if (cursor == -1){
        fseek(fptr_pops, hp->next, SEEK_SET);
        hp->next+= rp->regSize;
        hp->num_pops++;
        write_reg_pops(rp, fptr_pops);
        return -1*(hp->next - rp->regSize);
    }

    // Caso inserção na primeira posição da pilha
    if (prev == -1){
        hp->stack = reg_cur.stack;
    }
    
    // Caso de inserção em alguma posição no meio da pilha
    else{
        reg_prev.stack = reg_cur.stack;
        reg_prev.rem = '1';
        fseek(fptr_pops, prev, SEEK_SET);
        write_reg_pops_as_removed(&reg_prev, fptr_pops);
    }

    rp->rem = '0';
    rp->stack = -1;
    rp->regSize = reg_cur.regSize;

    fseek(fptr_pops, cursor, SEEK_SET);
    write_reg_pops(rp, fptr_pops);

    hp->removed_count--;
    hp->num_pops++;

    return -1*cursor;
}
