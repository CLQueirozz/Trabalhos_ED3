//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "stackt2.h"

// Apaga um registro do arquivo pops, empilhando o seu byteoffset de maneira decrescente
int remove_from_pops(RegPoPs* regpops, const long int byteoffset, HeaderPoPs* headerpops, FILE* fptr_pops){
    
    if (fptr_pops == NULL) 
        return return_error(POPS_FILE_ERROR, "unremove_from_pops", 1);

    if (headerpops->stack == -1){
        headerpops->stack = byteoffset;
        headerpops->num_pops--;
        headerpops->removed_count=1;
        regpops->stack = -1;
        regpops->rem = '1';
        fseek(fptr_pops, byteoffset, SEEK_SET);
        write_reg_pops_as_removed(regpops, fptr_pops);
        return OK;
    }

    RegPoPs reg_cur;
    RegPoPs reg_prev = reg_cur;
    long int cursor = headerpops->stack;
    long int prev = -1;

    while (cursor != -1){
        fseek(fptr_pops, cursor, SEEK_SET);
        read_reg_pops(&reg_cur, fptr_pops);

        if (reg_cur.regSize < regpops->regSize)
            break;

        reg_prev = reg_cur;
        prev = cursor;
        cursor = reg_cur.stack;
    }

    if (prev == -1){
        headerpops->stack = byteoffset;
    }
    
    else{
        reg_prev.rem = '1';
        reg_prev.stack = byteoffset;
        fseek(fptr_pops, prev, SEEK_SET);
        write_reg_pops_as_removed(&reg_prev, fptr_pops);
    }

    regpops->rem = '1';
    regpops->stack = cursor;
    fseek(fptr_pops, byteoffset, SEEK_SET);
    write_reg_pops_as_removed(regpops, fptr_pops);

    headerpops->removed_count++;
    headerpops->num_pops--;

    return OK;
}

// Insere um novo registro ou em um byteoffset da pilha de removidos, seguindo a regra do worst fit, ou no fim do arquivo
long int insert_in_pops(RegPoPs* regpops, HeaderPoPs* headerpops, FILE* fptr_pops) {

    if (fptr_pops == NULL) 
        return return_error(POPS_FILE_ERROR, "insert_in_pops", 1);

    // Caso pilha vazia (insere no fim do arquivo pops)
    if (headerpops->stack == -1){
        fseek(fptr_pops, headerpops->next, SEEK_SET);
        headerpops->next+= regpops->regSize;
        headerpops->num_pops++;
        write_reg_pops(regpops, fptr_pops);
        return -1*(headerpops->next - regpops->regSize);
    }

    RegPoPs reg_cur;
    RegPoPs reg_prev = reg_cur;
    long int cursor = headerpops->stack;
    long int prev = -1;

    while (cursor != -1){
        fseek(fptr_pops, cursor, SEEK_SET);
        read_reg_pops(&reg_cur, fptr_pops);

        if (reg_cur.regSize >= regpops->regSize)
            break;

        reg_prev = reg_cur;
        prev = cursor;
        cursor = reg_cur.stack;
    }

    // Caso registro novo for grande demais para todos os espaços já existentes (insere no fim do arquivo pops)
    if (cursor == -1){
        fseek(fptr_pops, headerpops->next, SEEK_SET);
        headerpops->next+= regpops->regSize;
        headerpops->num_pops++;
        write_reg_pops(regpops, fptr_pops);
        return -1*(headerpops->next - regpops->regSize);
    }

    // Caso inserção na primeira posição da pilha
    if (prev == -1){
        headerpops->stack = reg_cur.stack;
    }
    
    // Caso de inserção em alguma posição no meio da pilha
    else{
        reg_prev.stack = reg_cur.stack;
        reg_prev.rem = '1';
        fseek(fptr_pops, prev, SEEK_SET);
        write_reg_pops_as_removed(&reg_prev, fptr_pops);
    }

    regpops->rem = '0';
    regpops->stack = -1;
    regpops->regSize = reg_cur.regSize;

    fseek(fptr_pops, cursor, SEEK_SET);
    write_reg_pops(regpops, fptr_pops);

    headerpops->removed_count--;
    headerpops->num_pops++;

    return -1*cursor;
}


// Atualiza um registro em disco e na lista de indices
int update_regpops(RegPoPs* old_rp, HeaderPoPs* hp, FILE* fptr_pops, Filter* update, Node* begin, long int offset){
    if (fptr_pops == NULL)
        return return_error(POPS_FILE_ERROR, "update_regpops", 1);

    RegPoPs new_rp = *old_rp;
    build_reg_pops_from_update(update, &new_rp);

    // Registro atualizado é grande demais para o espaço velho
    if (new_rp.regSize > old_rp->regSize){
        if (remove_from_pops(old_rp, offset, hp, fptr_pops) >= ERROR)
            return return_error(ERROR, "update_regpops", 2);

        offset = insert_in_pops(&new_rp, hp, fptr_pops);

        if (offset >= ERROR)
            return return_error(ERROR, "update_regpops", 3);
    }

    // Registro atualizado cabe no espaço velho
    else{
        new_rp.regSize = old_rp->regSize;

        fseek(fptr_pops, offset, SEEK_SET);
        if (write_reg_pops_as_removed(old_rp, fptr_pops) >= ERROR)
            return return_error(ERROR, "update_regpops", 4);

        fseek(fptr_pops, offset, SEEK_SET);
        if (write_reg_pops(&new_rp, fptr_pops) >= ERROR)
            return return_error(ERROR, "update_regpops", 5);
    }

    if (offset < 0) offset*=-1; 

    remove_from_list(&begin, old_rp->idPoPs);
    insert_in_list(&begin, new_rp.idPoPs, offset);

    return OK;
}
