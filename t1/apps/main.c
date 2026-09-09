//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include "functionalities.h"

int process_command(const int command_num){
    int result;

    switch (command_num){
        case 1: result = func1(); break;
        case 2: result = func2(); break;
        case 3: result = func3(); break;
        case 4: result = func4(); break;
        case 5: result = func5(); break;
        case 6: result = func6(); break;
        case 7: result = func7(); break;
        default: result = something_went_wrong(USER_ERROR, "process_command", 1);
    }

    return result;
}

int main(){

    char command[150];
    fgets(command, 148, stdin);

    char* token = strtok(command, " ");
    int command_num = atoi(token);    // Qual funcionalidade eh

    int result = process_command(command_num);
    if (result >= ERROR) printf("Falha no processamento do arquivo.\n");


    return 0;

}