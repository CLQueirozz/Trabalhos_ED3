
#include "utilst2.h"
#include "headert2.h"
#include "reg_pops.h"

typedef struct Node{
    int idPoPs;
    long int byteOffSet;
    struct Node* next;
    
} Node;

Node* create_list(FILE* fptr_bin);
void FreeList(Node *begin);
