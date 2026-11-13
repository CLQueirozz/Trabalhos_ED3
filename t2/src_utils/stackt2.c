//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "stackt2.h"

// Apaga um registro do arquivo pops, empilhando o seu byteoffset de maneira decrescente na pilha de removidos
// O fptr_pops pode vir apontando para qualquer lugar do arquivo pops
// O fptr_pops volta apontando para o primeiro byte do sucessor do registro que foi removido do arquivo pops
int remove_from_pops(RegPoPs* regpops, const long int byteoffset, HeaderPoPs* headerpops, FILE* fptr_pops){
    
    if (fptr_pops == NULL) 
        return return_with_error(POPS_FILE_ERROR, "remove_from_pops", 1);

    RegPoPs reg_cur;
    RegPoPs reg_prev = reg_cur;
    long int cursor = headerpops->stack;
    long int prev = -1;

    // Desce a pilha
    while (cursor != -1){
        fseek(fptr_pops, cursor, SEEK_SET);
        if (read_reg_pops(&reg_cur, fptr_pops) >= ERROR)
            return return_with_error(ERROR, "remove_from_pops", 2);

        if (reg_cur.regSize < regpops->regSize)
            break;

        reg_prev = reg_cur;
        prev = cursor;
        cursor = reg_cur.stack;
    }

    // Caso pilha vazia ou inserindo antes da primeira posição da pilha
    if (prev == -1)
        headerpops->stack = byteoffset;
    

    // Caso inserindo no meio da pilha
    else{
        reg_prev.stack = byteoffset;
        fseek(fptr_pops, prev, SEEK_SET);
        if (write_reg_pops_as_removed(&reg_prev, fptr_pops) >= ERROR)
            return return_with_error(ERROR, "remove_from_pops", 3);
    }

    headerpops->num_pops--;
    headerpops->removed_count++;
    regpops->rem = '1';
    regpops->stack = cursor;
    fseek(fptr_pops, byteoffset, SEEK_SET);
    if (write_reg_pops_as_removed(regpops, fptr_pops) >= ERROR)
        return return_with_error(ERROR, "remove_from_pops", 4);

    return OK;
}

// Insere um novo registro em um byteoffset da pilha de removidos (usando worst fit) ou então no fim do arquivo
// Se der certo, retorna o offset de onde o registro foi inserido multiplicado por -1
// O fptr_pops pode vir apontando para qualquer lugar do arquivo pops
// O fptr_pops pode voltar apontando para o primeiro byte de algum registro ou para o fim do arquivo pops
long int insert_in_pops(RegPoPs* regpops, HeaderPoPs* headerpops, FILE* fptr_pops) {

    if (fptr_pops == NULL) 
        return return_with_error(POPS_FILE_ERROR, "insert_in_pops", 1);

    headerpops->num_pops++;
    regpops->rem = '0';
    regpops->stack = -1;

    RegPoPs reg_cur;
    RegPoPs reg_prev = reg_cur;
    long int cursor = headerpops->stack;
    long int prev = -1;

    // Desce a pilha de removidos
    while (cursor != -1){
        fseek(fptr_pops, cursor, SEEK_SET);
        if (read_reg_pops(&reg_cur, fptr_pops) >= ERROR)
            return return_with_error(ERROR, "insert_in_pops", 2);

        if (reg_cur.regSize >= regpops->regSize)
            break;

        reg_prev = reg_cur;
        prev = cursor;
        cursor = reg_cur.stack;
    }

    // Caso registro novo maior que todos da pilha ou pilha vazia (insere no fim do arquivo pops)
    if (cursor == -1){
        fseek(fptr_pops, headerpops->next, SEEK_SET);
        headerpops->next+= regpops->regSize;
        if (write_reg_pops(regpops, fptr_pops) >= ERROR)
            return return_with_error(ERROR, "insert_in_pops", 3);
        return -1*(headerpops->next - regpops->regSize);
    }

    // Caso inserção na primeira posição da pilha
    if (prev == -1)
        headerpops->stack = reg_cur.stack;
    
    
    // Caso inserção em alguma posição no meio da pilha, um byteofset é removido da pilha
    else{
        reg_prev.stack = reg_cur.stack;
        fseek(fptr_pops, prev, SEEK_SET);
        if (write_reg_pops_as_removed(&reg_prev, fptr_pops) >= ERROR)
            return return_with_error(ERROR, "insert_in_pops", 4);
    }

    headerpops->removed_count--;
    regpops->regSize = reg_cur.regSize;
    fseek(fptr_pops, cursor, SEEK_SET);
    if (write_reg_pops(regpops, fptr_pops) >= ERROR)
        return return_with_error(ERROR, "insert_in_pops", 5);

    return -1*cursor;
}


// Atualiza um registro em disco e na lista de indices
// O fptr_pops pode vir apontando para qualquer lugar do arquivo pops
// O fptr_pops pode voltar apontando para o primeiro byte de algum registro ou para o fim do arquivo pops
int update_regpops(RegPoPs* old_rp, HeaderPoPs* hp, FILE* fptr_pops, Filter* update, Node* begin, long int offset){
    if (fptr_pops == NULL)
        return return_with_error(POPS_FILE_ERROR, "update_regpops", 1);

    RegPoPs new_rp = *old_rp;
    build_reg_pops_from_update(update, &new_rp);

    // Registro atualizado é grande demais para o espaço original: apaga e insere em outra posição
    if (new_rp.regSize > old_rp->regSize){
        if (remove_from_pops(old_rp, offset, hp, fptr_pops) >= ERROR)
            return return_with_error(ERROR, "update_regpops", 2);

        offset = insert_in_pops(&new_rp, hp, fptr_pops);

        if (offset >= ERROR)
            return return_with_error(ERROR, "update_regpops", 3);
    }

    // Registro atualizado cabe no espaço original: apaga e sobrescreve na mesma posição
    else{
        new_rp.regSize = old_rp->regSize;   // Preserva o tamanho original do espaço

        fseek(fptr_pops, offset, SEEK_SET);
        if (write_reg_pops_as_removed(old_rp, fptr_pops) >= ERROR)
            return return_with_error(ERROR, "update_regpops", 4);

        fseek(fptr_pops, offset, SEEK_SET);
        if (write_reg_pops(&new_rp, fptr_pops) >= ERROR)
            return return_with_error(ERROR, "update_regpops", 5);
    }

    if (offset < 0) 
        offset*=-1; 

    if (remove_from_list(&begin, old_rp->idPoPs) >= ERROR)
        return return_with_error(ERROR, "update_regpops", 6);

    insert_in_list(&begin, new_rp.idPoPs, offset);

    return OK;
}
