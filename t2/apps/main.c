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
        case 1: func8(); break;
        case 2: func9(); break;
        case 3: func10(); break;
        case 4: func11(); break;
        case 5: func12(); break;
        case 6: func13(); break;
        case 7: func14(); break;
    }

    return 0;
}