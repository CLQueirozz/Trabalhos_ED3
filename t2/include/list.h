#ifndef LST_H
#define LST_H

#include "utilst2.h"
#include "reg_popst2.h"
#include "headert2.h"

typedef struct Node{
    int idPoPs;
    long int byteOffSet;
    struct Node* next;
}Node;

int insert_in_list(Node** begin, int idPoPs, long int byteoffset);
int remove_from_list(Node** begin, int idPoPs);
long int get_offset_from_list(Node** begin, int idPoPs);
int write_list_node(const Node* node, FILE* fptr_index);
int read_list_node(Node* node, FILE* fptr_index);
int create_list(Node** begin, const HeaderPoPs* hp, FILE* fptr_pops);
void free_list(Node *begin);
int save_list(Node* begin, HeaderIndex* hi, char* filename_index, FILE* fptr_index);

#endif

