#include "list.h"


Node* create_list(FILE* fptr_bin) {
    Node *begin = NULL;
    RegPops temp;
    long int byteOffSet = 25;
    int result;

    while ((result = read_reg_pops(&temp, fptr_bin)) == OK || result == OK_EMPTY) {

        Node *newNode = malloc(sizeof(Node));

        if (result == OK_EMPTY)
        {
            byteOffSet += temp.regSize;
            continue;
        }

        if (newNode == NULL) {
            printf("Erro: Memória insuficiente para criar novos nós!\n");
            fclose(fptr_bin);
            FreeList(begin);
            return NULL;
        }
        

        newNode->byteOffSet = byteOffSet;
        byteOffSet += temp.regSize;
        newNode->idPoPs = temp.idPoPs;
        newNode->next = NULL;

        if (begin == NULL || newNode->idPoPs < begin->idPoPs) {
            newNode->next = begin;
            begin = newNode;
        } else {
            Node *previous = begin;

            while (previous->next != NULL && previous->next->idPoPs < newNode->idPoPs) {
                previous = previous->next;
            }

            newNode->next = previous->next;
            previous->next = newNode;
        }
    }

    fclose(fptr_bin);
    return begin;
}


void FreeList(Node *begin) {
    Node *atual = begin;
    while (atual != NULL) {
        Node *next = atual->next;
        free(atual);
        atual = next;
    }
}
