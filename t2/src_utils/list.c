#include "list.h"


Node* create_list(FILE* fptr_bin) {
    Node *begin = NULL;
    RegPops temp;
    long int byteOffSet = 25;

    while (fread(&temp, sizeof(RegPops), 1, fptr_bin) == 1) {

        Node *newNode = malloc(sizeof(Node));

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
