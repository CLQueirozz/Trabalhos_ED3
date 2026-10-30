//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "func9.h"


// CREATE INDEX
void func9(){

    // Separa o comando em arquivoEntrada.bin e arquivoIndicePrimario.bin
    char* token = strtok(NULL, " ");  // Nome do arquivo pops
    char filename_pops[30];
    strcpy(filename_pops, token);

    token = strtok(NULL, " \n\r");  // Nome do arquivo index
    char filename_index[30];
    strcpy(filename_index, token);

    // Abre os arquivos, lê os headers
    FILE* fptr_pops;
    HeaderPoPs hp;
    FILE* fptr_index;
    HeaderIndex hi;

    if (initialize_files(&fptr_pops, filename_pops, &hp, &fptr_index, filename_index, NULL, '0') >= ERROR)
        exit_with_error(fptr_pops, fptr_index, 10);

    hi.status = '0';
    if (write_header_index(&hi, fptr_index) >= ERROR)
        exit_with_error(fptr_pops, fptr_index, 20);

    Node* begin = create_list(&hp, fptr_pops);

    Node* atual = begin;
    while(atual != NULL){
        write_list_node(atual, fptr_index);
        atual = atual->next;
    }

    hi.status = '1';
    if (write_header_index(&hi, fptr_index) >= ERROR){
        free_list(begin);
        exit_with_error(fptr_pops, fptr_index, 30);
    }
        
    free_list(begin);
    fclose(fptr_pops);
    fclose(fptr_index);

    BinarioNaTela(filename_index);
}

