//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "func8.h"
#include "func9.h"
#include "func10.h"
#include "func11.h"
#include "func12.h"
#include "func13.h"
#include "func14.h"


int main(){

    char command[150];
    fgets(command, 148, stdin);

    char* token = strtok(command, " ");
    int command_num = atoi(token);    // Qual funcionalidade eh

    switch (command_num){
        case 8: func8(); break;
        case 9: func9(); break;
        case 10: func10(); break;
        case 11: func11(); break;
        case 12: func12(); break;
        case 13: func13(); break;
        case 14: func14(); break;
        default: puts("Caso não existe!");
    }

    return 0;
}