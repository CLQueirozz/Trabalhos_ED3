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

    // Abre os arquivos
    FILE* fptr_pops = fopen(filename_pops, "rb");
    if (fptr_pops == NULL) 
        exit_with_error(fptr_pops, NULL);

    HeaderPoPs header_pops;
    if (read_header_pops(&header_pops, fptr_pops) >= ERROR)
        exit_with_error(fptr_pops, NULL);

    FILE* fptr_index = fopen(filename_index, "wb");
    if (fptr_index == NULL) 
        exit_with_error(fptr_pops, fptr_index);

    HeaderIndex header_index = create_header_index('0');
    if (write_header_index(&header_index, fptr_index) >= ERROR)
        exit_with_error(fptr_pops, fptr_index);

    Node* begin = create_list(fptr_pops);
    Node* atual = begin;
    while(atual!=NULL){
        fwrite(&atual->idPoPs, sizeof(int), 1, fptr_index);
        fwrite(&atual->byteOffSet, sizeof(long int), 1, fptr_index);
        atual = atual->next;
    }
    header_index.status = '1';
    if (write_header_index(&header_index, fptr_index) >= ERROR)
        exit_with_error(fptr_pops, fptr_index);
        
    FreeList(begin);
    fclose(fptr_pops);
    fclose(fptr_index);

    BinarioNaTela(filename_index);
}

