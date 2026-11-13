#include "list.h"

// Insere um par (idPoPs, byteoffset) na lista de indices em ordem ASC
int insert_in_list(Node** begin, int idPoPs, long int byteoffset){

    Node *new_node = malloc(sizeof(Node));

    if (new_node == NULL)
        return return_with_error(MEMORY_ERROR, "insert_in_list", 1);

    new_node->byteOffSet = byteoffset;
    new_node->idPoPs = idPoPs;
    new_node->next = NULL;

    // Caso a lista esteja vazia, ou o primeiro idPoPs da lista seja maior que o que estamos inserindo
    if ((*begin) == NULL || new_node->idPoPs < (*begin)->idPoPs) {
        new_node->next = (*begin);
        (*begin) = new_node;
        return OK;
    }

    Node *previous = (*begin);

    while (previous->next != NULL && previous->next->idPoPs < new_node->idPoPs)
        previous = previous->next;

    new_node->next = previous->next;
    previous->next = new_node;

    return OK;

}


// Remove um par (idPoPs, byteoffset) da lista de indices a partir do idPoPs
int remove_from_list(Node** begin, int idPoPs){

    if ((*begin) == NULL)
        return OK_EMPTY;

    // Caso idPoPs já é o primeiro da lista
    if ((*begin)->idPoPs == idPoPs){
        Node* temp = *begin;
        *begin = temp->next;
        free(temp);
        return OK;
    }

    Node *previous = (*begin);

    while ((previous->next != NULL) && (previous->next->idPoPs != idPoPs)){
        if (previous->next->idPoPs > idPoPs) // idPoPs não está na lista
            return OK_EMPTY;

        previous = previous->next;
    }
    // Percorreu a lista inteira e não achou o idPoPs
    if (previous->next == NULL)
        return OK_EMPTY;
     
    Node* temp = previous->next;
    previous->next = temp->next;
    free(temp);

    return OK;
}


// Retorna o byteoffset de um registro pops a partir de seu idPoPs
// Se o idPoPs não estiver na lista, retorna OK_EMPTY
long int get_offset_from_list(Node** begin, int idPoPs){

    // Caso lista vazia
    if ((*begin) == NULL)
        return OK_EMPTY;

    // Caso o idPoPs seja o primeiro da lista
    if ((*begin)->idPoPs == idPoPs)
        return (*begin)->byteOffSet;
    
    Node *previous = (*begin);

    while ((previous->next != NULL) && (previous->next->idPoPs < idPoPs))
        previous = previous->next;
    
    // O idPoPs não está na lista (não é o ultimo nó, ou já estourou sua posição)
    if (previous->next == NULL || previous->next->idPoPs != idPoPs) 
        return OK_EMPTY;

    return previous->next->byteOffSet;
}


// Escreve regsitro do arquivo index em disco
// O fptr_index tem que vir apontando para o primeiro byte do nó que será escrito no arquivo index
// O fptr_index volta apontando para o primeiro byte do sucessor do nó que foi escrito no arquivo index
int write_list_node(const Node* node, FILE* fptr_index){

    if (fptr_index == NULL)
        return return_with_error(INDEX_FILE_ERROR, "write_node", 1);
    
    fwrite(&(node->idPoPs), INT_SIZE, 1, fptr_index);
    fwrite(&(node->byteOffSet), LONG_INT_SIZE, 1, fptr_index);

    return OK;
}


// Lê registro do arquivo index do disco
// O fptr_index tem que vir apontando para o primeiro byte do nó que será lido do arquivo index
// O fptr_index volta apontando para o primeiro byte do sucessor do nó que foi lido do arquivo index
int read_list_node(Node* node, FILE* fptr_index){

    if (fptr_index == NULL)
        return return_with_error(POPS_FILE_ERROR, "read_list_node", 1);

    fread(&(node->idPoPs), INT_SIZE, 1, fptr_index);
    fread(&(node->byteOffSet), LONG_INT_SIZE, 1, fptr_index);

    return OK;
}


// Cria a lista encadeada de indices a partir dos registros não deletados do arquivo pops
// O fptr_pops tem que vir apontando para o primeiro byte do primeiro registro
// O fptr_pops volta apontando para o fim do arquivo
int create_list(Node** begin, const HeaderPoPs* hp, FILE* fptr_pops){
    *begin = NULL;
    RegPoPs temp;
    long int byteOffSet = HEADER_POPS_SIZE;
    int result;

    for (int i=0; i < hp->num_pops + hp->removed_count; i++) {
        result = read_reg_pops(&temp, fptr_pops);

        // Ignora registros deletados
        if (result == OK_EMPTY){
            byteOffSet += temp.regSize;
            continue;
        }

        if (insert_in_list(begin, temp.idPoPs, byteOffSet) >= ERROR)
            return return_with_error(ERROR, "create_list", 1);
        

        byteOffSet += temp.regSize;
    }

    return OK;
}


// Reescreve a lista atualizada da memória no disco
// O fptr_index pode vir apontando para qualquer lugar
// O fptr_index volta apontando para o primeiro byte do primeiro registro do arquivo index, em modo wb
int save_list(Node* begin, HeaderIndex* hi, char* filename_index, FILE* fptr_index){

    freopen(filename_index, "wb", fptr_index);

    if (fptr_index == NULL)
        return return_with_error(INDEX_FILE_ERROR, "save_list", 1);

    fseek(fptr_index, HEADER_INDEX_SIZE, SEEK_SET);

    Node* atual = begin;
    while(atual != NULL){
        if (write_list_node(atual, fptr_index) >= ERROR)
            return return_with_error(ERROR, "save_list", 2);
        atual = atual->next;
    }

    hi->status = '1';
    if (write_header_index(hi, fptr_index) >= ERROR)
        return return_with_error(ERROR, "save_list", 3);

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

