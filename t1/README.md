# Trabalhos_ED3

## utils
No utils.h, estão as funções:

### void BinarioNaTela(char *arquivo):
- Dos monitores. É só dar fclose no arquivo binário, e daí passar o nome do arquivo binário para ela.

### void ScanQuoteString(char *str):
- Dos monitores. Para este trabalho, eu não vejo muita utilidade pq as strings q estamos lidando (as unidades de medida da velocidade) todas tem apenas 1 caracter, então dá para acessar esse caracter pelo indice sem se preocupar com reescrever a string. Exemplo de como eu fiz:
```c
    if (strcmp(field, "unidadeMedida") == 0){ // Verifica se o usuário digitou unidadeMedida
        filter->value = value[1] - '\0';  // value é o valor da unidadeMedida que o usuário digitou. Se ele digitou:"G", então value[1] é o G
    }
```

### int something_went_wrong(const int error_code, const char* function_name, const int error_place):
- Serve para printar debugs que ocorrem ao longo da execução do programa e para centralizar o tratamento de erros. Ao verificar por erros no programa, (tipo se a memória alocou certo ou se abriu o arquivo corretamente) é ideal retornar sempre com a função something_went_wrong. Passe para ela um código de erro (os códigos de erro estão todos definidos no utils.h), uma string contendo o nome da função e um número inteiro qualquer para diferenciar as chamadas de erro dentro de uma mesma função. Exemplos:

```c
    #include "t1/include/funcionalities.h"

    // Exemplo do arquivo reg.c
    int write_reg_(const Reg* reg, FILE* fptr){

    if (fptr == NULL)
    return something_went_wrong(FILE_ERROR, "write_reg", 1);

    // Resto da função para caso o ponteiro do arquivo estiver certo ...
    
    return OK;
    }

    // Exemplo do arquivo functionalities.c
    int func1(){
        //...
        write_result = write_reg(&reg, fptr_bin);  

        // Verifica se a write_reg deu erro, e se deu, usa a something_went_wrong para retornar para main.c
        if (write_result >= ERROR) { 
            free(filename_bin);
            return something_went_wrong(ERROR, "func1", 100);
        }
        /...
    }
```

- Para testar a something_went_wrong, eu recomento, **primeiro trocar a variável DEBUG que está no utils.h para ERROR**, e aí rodar os seguintes comandos no terminal:

```bash
make
make run
1 conectaPoPs.csv teste.bin # Cerifique-se que não existe o arquivo teste.bin antes de rodar isso
# Vai mostrar um número float aq, ignore
make run
3 teste.bin 1
1 abc 3
```

- Espera-se que apareça um erro da função field_value_to_condition, depois da build_filter, depois da func3 e depois a mensagem padrão de erro que está na especificação.

**No utils.h também tem várias constantes úteis para usar ao longo do projeto.**


## reg

No reg.h, está a definição do struct Reg, que imita os registros da especificação, e as seguintes funções prinicipais para manipular esses registros no arquivo binário:

### Reg create_reg():
- Cria e retorna um registro padrão

### int write_reg(const Reg* reg, FILE* fptr):
- Recebe um struct Reg e escreve todo o seu conteudo no arquivo binário. Vai retornar um int dizendo se deu certo ou não, que é importante verificar e usar a something_went_wrong se deu erro. Para a funcionalidade de UPDATE e de INSERT dá para usar essa função. Exemplo de uso:
```c
    Reg reg = create_reg();
    write_result = write_reg(&reg, fptr_bin); // Passe o reg por referência!
```

### int write_reg_metadata(const Reg* reg, FILE* fptr):
- Recebe um struct Reg e escreve apenas os seus metadados (removido, encadeamento_pilha) no arquivo binário. Ainda não foi utilizado no código atual, mas para a funcionalidade de deletar registros vai ser útil para só trocar que o registro foi removido e empilhar os RRN.

### int read_reg(Reg* reg, int ignore_rem, FILE* fptr):
- Recebe um struct Reg e armazena nele um registro lido do binário. **Importante!**: Caso queira ignorar registros removidos, passe 1 para o parâmetro `ignore_rem`, e verifique se a função read_reg retornou o código OK_EMPTY. Exemplo de uso:
```c
    Reg reg;
    reg_result = read_reg(&reg, 1, fptr); // Passe reg por referência!
    if (reg_result == OK_EMPTY) continue; // Ignora registros deletados, apenas possível pq ignore_rem era 1!
```

### void print_reg(const Reg* reg);
- Printa o reg na tela seguindo as instruções da especificação. Exemplo de uso:
```c
    Reg reg;
    print_reg(&reg); // Passe reg por referência!
```


## header
No header.h, está a definição do struct Header, que imita o cabeçalho da especificação. As funções definidas aq são praticamente iguais as do reg.h.

## filter
No filter.h, tem um struct de Filter que imita o WHERE da especificação. Tem um atributo m_conditions, que representa quantas condições serão impostas na busca filtrada pelo registro e um atributo conditions que é um conjunto de structs Conditions. O struct Condition tem um atributo field, que diz respeito a qual coluna (idPoPs, idPoPsConectado, velocidade, unidadeMedida) estamos filtrando e um atributo value, que diz respeito a qual deve ser o valor dessa coluna para que a busca dê certo. Muito cuidado que o value é um int, e se o field for unidadeMedida, estamos lidando com a busca por um char!

As funções do filter.h são:
### int field_value_to_condition(Condition* condition, const char* field, const char* value):
- Recebe a string que o usuário digitou para o field (qual coluna é), a string que o usuário digitou para o value (qual deve ser o valor dessa coluna) e traduz isso para um struct Condition. Exemplo de uso:
```c 
    char buffer[100];
    fgets(buffer, 98, stdin);   // Lê a linha do filtro: (m nomeCampo_1 valorCampo_1 ... nomeCampo_m valorCampo_m)

    char* token = strtok(buffer, " "); // Pega o m 
    int m = atoi(token);    // Passa para int

    Filter filter;
    filter.m_conditions = m;    // Guarda quantas condições são
    filter.conditions = malloc(m*sizeof(conditions)); // Alocação dinamica das condições
    
    char field[20];
    char value[20];
    int filter_result;

    for (int i = 0; i < m; i++){
        token = strtok(NULL, " "); // Pega o nomeCampo_i
        strcpy(field, token); 

        token = strtok(NULL, " ");  // Pega o valorCampo_i
        strcpy(value, token);

        filter_result = field_value_to_condition(&(filter.condition[i]), field, value); // Passe a condição_i por referência!
    }
```
### int build_filter(Filter* filter, char* command):
- O propósito da build_filter é quebrar a string command no m_conditions e em filtros usando a field_value_to_condition. Exemplo de uso da build_filter:
```c
    char buffer[200];
    int i = 0;
    int n_selects = 5; // Quantas buscas filtradas eu vou vou fazer. (na prática, o n_selects é fgetisado do usuário)
    Filter* filters = malloc(n_selects*sizeof(Filter)); // Alocação dinâmica, pq o usuário q determina quantas buscas

    int filter_result;

    // Percorre as n_selects linhas de filtro: (m nomeCampo_1 valorCampo_1 ... nomeCampo_m valorCampo_m)
    while((i < n_selects) && (fgets(buffer, 198, stdin) != NULL)){
         // Para cada linha de filtro, passe por referência um dos filtros (que foram alocados logo acima) para a build_filters
        filter_result = build_filter(&(filters[i]), buffer);
        i++;
    }
```

### int reg_matches_filter(const Filter* filter, const Reg* reg):
- A reg_matches_filter recebe um struct Reg, que já está com os dados recém lidos do arquivo, e um struct Filter e vê se o registro se enquadra no filtro. Exemplo de uso:
```c
    Reg reg;
    int reg_result;
    int match_result;

    Filter* filters = build_filter(/*Imagine que usamos a build_filter direitinho, essa linha está muito errada!!!*/);

    for (int j = 0; j < header.next; j++){  // Itera sobre os registros do arquivo
        reg_result = read_reg(&reg, 1, fptr); // Lê o registro

        if (reg_result == OK_EMPTY) continue; // Ignora registros deletados

        match_result = reg_matches_filter(&(filters[i]), &reg); // Passe tudo por referência!
        if (match_result == MATCH){ // O filtro corresponde ao registro
            print_reg(&reg);
        }
    }   
```

### void print_condition(const Condition* condition):
- A função print_condition, chocantemente, imprime um struct Condition na tela. Serve para debug. É só passar a condição por referência.

### void print_filter(const Filter* filter):
- Ainda mais inesperadamente, a função print_filter imprime um struct Filter na tela e todas as Conditions que estão aninhadas no filtro. Também para debug. Passe o filtro por referência.

### void free_filters(Filter* filters, const int n_filters):
- Como a quantidade de SELECTs, DELETEs e UPDATEs é definida pelo usuário, é necessário alocar dinâmicamente um conjunto de structs Filter para essas funcionalidades. Para liberar essa memória, é só passar os filtros e quantos filtros são para a função free_filters. Exemplo de uso:
```c
    int n_filters = um_numero_lá;
    Filter* filters = malloc(n_filters * sizeof(filters));
    free_filters(filters, n_filters);

```


## funcionalities
No funcionalities.c estão dispostos os espaços para as 7 funcionalidades da especificação. Já tem os espaços das funcionalidades 4-7. 
Se eu tivesse que fazer essas funcionalidades, eu começaria criando um arquivo RRN.c e RRN.h para funções com a lógica de empilhar e desempilhar os rrn, e usaria o struct Filter também para guardar quais campos o usuário quer trocar na funcionalidade de UPDATE. Por fim, lembre-se de:
- Usar a something_went_wrong e os códigos de retorno (dispostos no utils.h)
- Dar fclose
- Mudar o Makefile se criar arquivos novos
- Chamar a binarioNaTela quando necessário (e que o arquivo binário tem q estar fechado antes de chamar ela)
- Liberar os filtros (free_filters)
- Respirar fundo
- Se divertir :)

## Como executar o progama?

Para compilar: use `make`
Para rodar: use `make run`

Para compilar com o valgrind: use `make val`
Para rodar com o valgrind: use `make run_val`

## Como enviar para o runcodes?

No terminal, use o comand `./runcodes.sh`. Ele gera o .zip com as 5 pastas mais o Makefile, e aí é só submeter esse .zip pro runcodes.



