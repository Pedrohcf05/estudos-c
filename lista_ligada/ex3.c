#include <stdio.h>
#include <stdlib.h>

#define true 1
#define false 0

typedef int bool;

typedef int TIPOCHAVE;

typedef struct {
    TIPOCHAVE chave;
    char nome[51];      // para o nome do cliente
    int tempoChegada;          // para o tempo em segundos do cliente
    int qnt;            // para a quantidade de produtos do cliente
    // outros campos...
} REGISTRO;

typedef struct aux {
    REGISTRO reg;
    struct aux* prox;
} ELEMENTO;

typedef ELEMENTO* PONT;

typedef struct {
    PONT inicio;
} LISTA;

void inicializarLista(LISTA* l) {
        l->inicio = NULL;
    }

int tamanho(LISTA* l) {
    PONT end = l->inicio;
    if(end == NULL ) return false;
    int tam = 0;
    while(end != NULL) {
        tam++;
        end = end->prox;
    }
    return tam;
}

void exibirLista(LISTA* l) {
    PONT end = l->inicio;
    printf("Lista: \" ");
    while(end != NULL) {
        printf("%i ", end->reg.chave);
        end = end->prox;
    }
    printf("\"\n");
}

bool insere(LISTA* l, REGISTRO reg, int pos) {
    if(pos < 0 || pos > tamanho(l)) return false;   // validar posição
    PONT novo = (PONT) malloc(sizeof(ELEMENTO));     // alocando memoria para o novo elemento
    if(novo == NULL) return false;
    novo->reg = reg;                                // o registro é copiado para dentro do elemento
    int i; 
    PONT p;
    if(pos == 0) {
        novo->prox = l->inicio;                     // o novo elemento aponta para o primeiro
        l->inicio = novo;                           // inicio passa a apontar para o novo
    }else{
        p = l->inicio;                              // p recebe o endereço do inicio
        for(i = 0; i < pos -1; i++){                // leva p até o endereço anterior ao que queremos colocar o novo elemento
            p = p->prox;                            // não altera a lista, só move a variavel p
        }
        novo->prox = p->prox;                       // o novo aponta para o sucessor
        p->prox = novo;                             // o anterior aponta para o novo
    }
    return true;
}

bool exclui(LISTA* l, int pos) {
    if(pos < 0 || pos > tamanho(l) - 1) return false;
    PONT p;
    PONT apagar;
    int i;
    if(pos == 0) {
        apagar = l->inicio;                         // o ponteiro auxiliar que será utilizado para excluir recebe o endereço do elemento inicial
        l->inicio = apagar->prox;                   // o elemento inicial passa a apontar para ninguem
    }else {
        p = l->inicio;                              // p recebe o endereço do inicio
        for(i = 0; i < pos - 1; i++) p = p->prox;   // leva p até o endereço anterior ao que queremos excluir
        apagar = p->prox;                           // apagar recebe o endereço do elemento a ser excluído
        p->prox = apagar->prox;                     // p recebe o endereço do sucessor do elemento excluído
    }
    free(apagar);                                   // libera a memoria do elemento excluído
    return true;
}

void reinicializarLista(LISTA* l) {
    PONT end = l->inicio;       // Ponteiro auxiliar que recebe o endereço do elemento inicial
    while(end != NULL) {        // enquanto end nao for o ultimo elemento, continue
        PONT apagar = end;      // Ponteiro auxiliar que recebe o elemento que será excluído
        end = end->prox;        // avança para o proximo elemento
        free(apagar);           // libera memoria do elemento excluido
    }
    l->inicio = NULL;           // apos apagar tudo, inicio recebe NULL
}

int main(){
    LISTA cliente;

    inicializarLista(&cliente);

    int K; // Onde K é o tempo que o caixa leva para registrar um unico produto.
    int C; // Onde C é o número de clientes.

    printf("Digite o tempo (em segundos) que o caixa leva para registrar um unico produto:\n");
    scanf("%d", &K);
    printf("Digite a quantidade de clientes que serao atendidos:\n");
    scanf("%d", &C);

    REGISTRO reg;
    

    for(int i = 0; i < C; i++) {
        scanf("%50s", reg.nome);
        scanf("%d", &reg.tempoChegada);
        scanf("%d", &reg.qnt);
        insere(&cliente, reg, i);
    }
    printf("\n");

    int tempoSaida = 0;

    for(int j = 0; j < C; j++){
         int duracao = 10 + (cliente.inicio->reg.qnt * K);
        
         if(tempoSaida > cliente.inicio->reg.tempoChegada){
            tempoSaida = duracao + tempoSaida;
         }else{
            tempoSaida = duracao + cliente.inicio->reg.tempoChegada;
         }

         printf("%s %d %d\n", cliente.inicio->reg.nome, cliente.inicio->reg.tempoChegada, tempoSaida);

         exclui(&cliente, 0);
    }



    return 0;
}