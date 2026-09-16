//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "func1.h"
#include "func2.h"
#include "func3.h"
#include "func4.h"
#include "func5.h"
#include "func6.h"
#include "func7.h"



int main(){

    char command[150];
    fgets(command, 148, stdin);

    char* token = strtok(command, " ");
    int command_num = atoi(token);    // Qual funcionalidade eh

    switch (command_num){
        case 1: func1(); break;
        case 2: func2(); break;
        case 3: func3(); break;
        case 4: func4(); break;
        case 5: func5(); break;
        case 6: func6(); break;
        case 7: func7(); break;
    }
    return 0;
}