//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "func6.h"

// INSERT INTO table (...)
void func6(){

    // Separa o comando em arquivoEntrada.bin e n
    char* token = strtok(NULL, " ");  // Nome do arquivo
    char filename_bin[30];
    strcpy(filename_bin, token);

    token = strtok(NULL, " ");  // Quantos inserts são
    int n_inserts = atoi(token);

    // Abre o arquivo, lê o header, troca para inconsistente
    FILE* fptr = fopen(filename_bin, "rb+");
    
    if (fptr == NULL)
        exit_with_error(fptr);

    Header header;
    if (read_header(&header, fptr) >= ERROR || set_inconsistent_status(&header, fptr) >= ERROR)
        exit_with_error(fptr);

    // Percorre os n registros inseridos
    char buffer[200];
    int i = 0;

    for (int i = 0; i < n_inserts; i++){
        if (fgets(buffer, 198, stdin) == NULL)
            exit_with_error(fptr);

        Reg reg = build_reg_from_stdin(buffer);
        int free_rrn = header.stack; // Pega o RRN livre da pilha

        // Caso onde a pilha não está vazia (insere no topo da pilha)
        if(free_rrn != -1) {
            if(unstack_rrn(free_rrn, &header, fptr) >= ERROR)
                exit_with_error(fptr);

            fseek(fptr, HEADER_SIZE + free_rrn * REG_SIZE, SEEK_SET); // Usa o valor salvo

            if (write_reg(&reg, fptr) >= ERROR)
                exit_with_error(fptr);
        }

        // Caso onde a pilha está vazia (insere no fim do arquivo)
        else {
            fseek(fptr, 0, SEEK_END);

            if (write_reg(&reg, fptr) >= ERROR)
                exit_with_error(fptr);

            header.next++;
        }
    }
    
    header.status = '1';
    write_header(&header, fptr);    // Atualiza o cabecalho
    fclose(fptr);

    BinarioNaTela(filename_bin);
}
