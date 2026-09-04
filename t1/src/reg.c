//Integrantes da dupla:
// Cecília Luis de Queiroz - 16817870
// Thais Rodrigues Lindquist - 16813796

#include <reg.h>


// Reg default
Reg create_reg(){
    Reg reg;
    reg.rem = 0;
    reg.stack = -1;
    reg.idPoPs = -1;
    reg.idPopsConn = -1;
    reg.speed = -1;
    reg.unit = '$';

    return reg;
}


// Escreve registro em disco 
// Obs: fptr tem que estar já apontando para onde queremos escrever, e irá voltar apontando para depois do que for escrito!!!
int write_reg(const Reg* reg, FILE* fptr){

    if (fptr == NULL)
        return something_went_wrong(FILE_ERROR, "write_reg", 1);

    fwrite(&(reg->rem), CHAR_SIZE, 1, fptr);
    fwrite(&(reg->stack), INT_SIZE, 1, fptr);
    fwrite(&(reg->idPoPs), INT_SIZE, 1, fptr);
    fwrite(&(reg->idPopsConn), INT_SIZE, 1, fptr);
    fwrite(&(reg->speed), INT_SIZE, 1, fptr);
    fwrite(&(reg->unit), CHAR_SIZE, 1, fptr);

    return OK;
}


// Lê registro do disco
// Obs: fptr tem que estar já apontando para onde queremos ler, e irá voltar apontando para depois do que foi lido!!!
int read_reg(Reg* reg, int ignore_rem, FILE* fptr){

    if (fptr == NULL)
        return something_went_wrong(FILE_ERROR, "read_reg", 1);

    fread(&(reg->rem), 1, 1, fptr);

    // Se é para ignorar os removidos, retorna com flag de vazio
    if (ignore_rem == 1 && reg->rem == '1'){
        return OK_EMPTY;
    }

    fread(&(reg->stack), INT_SIZE, 1, fptr);
    fread(&(reg->idPoPs), INT_SIZE, 1, fptr);
    fread(&(reg->idPopsConn), INT_SIZE, 1, fptr);
    fread(&(reg->speed), INT_SIZE, 1, fptr);
    fread(&(reg->unit), CHAR_SIZE, 1, fptr);

    return OK;
}


// Printa o registro para tela
void print_reg(const Reg* reg){

    if (reg->idPoPs == -1) printf("%s ", NULO_str);
    else printf("%d ", reg->idPoPs);

    if (reg->idPopsConn == -1) printf("%s ", NULO_str);
    else printf("%d ", reg->idPopsConn);

    if (reg->speed == -1) printf("%s ", NULO_str);
    else printf("%d ", reg->speed);

    if (reg->unit == '$') printf("%s ", NULO_str);
    else printf("\"%c\"\n", reg->unit);

}