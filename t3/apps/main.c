//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "func15.h"
#include "func16.h"
#include "func17.h"
#include "func18.h"
#include "func19.h"
#include "func20.h"
#include "utilst3.h"

int main(){

    char command[150];
    fgets(command, 148, stdin);

    char* token = strtok(command, " ");
    func_num = atoi(token);    // Qual funcionalidade eh

    switch (func_num){
        case 15: func15(); break;
        case 16: func16(); break;
        case 17: func17(); break;
        case 18: func18(); break;
        case 19: func19(); break;
        case 20: func20(); break;
        default: puts("Caso não existe!");
    }

    return 0;
}