//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include <utils.h>


// Imprime erros para debug
int something_went_wrong(const int error_code, const char* function_name, const int error_place){

    if (DEBUG == 1){
        switch (error_code){

            case MEMORY_ERROR: 
                printf("Alocacao de memoria falhou"); break;

            case FILE_ERROR: 
                printf("Arquivo invalido"); break;

            case INCONSISTENT_ERROR: 
                printf("Arquivo inconsistente"); break;

            case VARIABLE_ERROR: 
                printf("Variavel invalida"); break;

            case USER_ERROR:
                printf("Usuário digitou algo errado"); break;

            default: 
                printf("Algo deu errado"); break;
        
        }

        printf(" (%s <%d>)\n", function_name, error_place);
    }

    return error_code;
}





