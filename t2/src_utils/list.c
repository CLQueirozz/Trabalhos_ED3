#include "list.h"

// Insere um par (idPoPs, byteoffset) na lista de indices ordenadamente
int insert_in_list(Node** begin, int idPoPs, long int byteoffset){

    Node *new_node = malloc(sizeof(Node));

    if (new_node == NULL)
        return return_error(MEMORY_ERROR, "insert_in_list", 1);

    new_node->byteOffSet = byteoffset;
    new_node->idPoPs = idPoPs;
    new_node->next = NULL;

    if ((*begin) == NULL || new_node->idPoPs < (*begin)->idPoPs) {
        new_node->next = (*begin);
        (*begin) = new_node;
    }

    else {
        Node *previous = (*begin);

        while (previous->next != NULL && previous->next->idPoPs < new_node->idPoPs)
            previous = previous->next;

        new_node->next = previous->next;
        previous->next = new_node;
    }

    return OK;

}


// Remove um par (idPoPs, byteoffset) da lista de indices a partir do idPoPs
int remove_from_list(Node** begin, int idPoPs){

    if ((*begin) == NULL)
        return OK_EMPTY;

    if ((*begin)->idPoPs == idPoPs){
        Node* temp = *begin;
        *begin = temp->next;
        free(temp);
        return OK;
    }

    Node *previous = (*begin);

    while ((previous->next != NULL) && (previous->next->idPoPs != idPoPs)){
        if (previous->next->idPoPs > idPoPs)
            return OK_EMPTY;
        previous = previous->next;
    }

    if (previous->next == NULL)
        return OK_EMPTY;
    

    else{
        Node* temp = previous->next;
        previous->next = temp->next;
        free(temp);
    }

    return OK;
}


// Retorna o byteoffset de um registro pops a partir de seu idPoPs
long int get_offset_from_list(Node** begin, int idPoPs){
    if ((*begin) == NULL)
        return OK_EMPTY;

    if ((*begin)->idPoPs == idPoPs)
        return (*begin)->byteOffSet;
    
    Node *previous = (*begin);

    while ((previous->next != NULL) && (previous->next->idPoPs < idPoPs))
        previous = previous->next;
    
    if (previous->next == NULL || previous->next->idPoPs != idPoPs) 
        return OK_EMPTY;

    return previous->next->byteOffSet;
}


// Escreve regsitro do arquivo index em disco
int write_list_node(const Node* node, FILE* fptr_index){

    if (fptr_index == NULL)
        return return_error(INDEX_FILE_ERROR, "write_node", 1);
    
    fwrite(&(node->idPoPs), INT_SIZE, 1, fptr_index);
    fwrite(&(node->byteOffSet), LONG_INT_SIZE, 1, fptr_index);

    return OK;
}


// Lê registro do arquivo index do disco
int read_list_node(Node* node, FILE* fptr_index){

    if (fptr_index == NULL)
        return return_error(POPS_FILE_ERROR, "read_list_node", 1);

    fread(&(node->idPoPs), INT_SIZE, 1, fptr_index);
    fread(&(node->byteOffSet), LONG_INT_SIZE, 1, fptr_index);

    return OK;
}


// Cria a lista encadeada de indices
Node* create_list(const HeaderPoPs* hp, FILE* fptr_pops){
    Node *begin = NULL;
    RegPoPs temp;
    long int byteOffSet = HEADER_POPS_SIZE;
    int result;

    for (int i=0; i < hp->num_pops + hp->removed_count; i++) {
        result = read_reg_pops(&temp, fptr_pops);
        if (result == OK_EMPTY){
            byteOffSet += temp.regSize;
            continue;
        }

        insert_in_list(&begin, temp.idPoPs, byteOffSet);
        byteOffSet += temp.regSize;
    }

    return begin;
}


// Reescreve a lista atualizada da memória no disco
int rewrite_list(Node* begin, HeaderIndex* hi, char* filename_index, FILE* fptr_index){

    freopen(filename_index, "wb", fptr_index);

    if (fptr_index == NULL)
        return return_error(INDEX_FILE_ERROR, "rewrite_list", 1);

    hi->status = '1';
    write_header_index(hi, fptr_index);

    Node* atual = begin;
    while(atual != NULL){
        write_list_node(atual, fptr_index);
        atual = atual->next;
    }

    return OK;
}

// Libera a memória alocada para a lista de indices
void free_list(Node *begin) {
    Node *atual = begin;
    while (atual != NULL) {
        Node *next = atual->next;
        free(atual);
        atual = next;
    }
}

