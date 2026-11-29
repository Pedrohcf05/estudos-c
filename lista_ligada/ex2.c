#include <stdio.h>
#include <stdlib.h>

#define true 1
#define false 0

typedef int bool;

typedef int TIPOCHAVE;

typedef struct {
    TIPOCHAVE chave;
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

void concatenaListas(LISTA* l1, LISTA* l2) {
    if(l1->inicio == NULL){
        l1->inicio = l2->inicio;
        l2->inicio = NULL;
        return;
    }
    PONT end = l1->inicio;          // ponteiro aponta para o inicio da lista 1
    while(end->prox != NULL) {      // enquanto existir um proximo elemento, continue
        end = end->prox;            // avança um elemento

    }
    end->prox = l2->inicio;         // concatena as listas
    l2->inicio = NULL;       
}


bool iguaisListas(LISTA* l1, LISTA* l2) {
    
    PONT p1 = l1->inicio;       // ponteiro para a lista 1
    PONT p2 = l2->inicio;       // ponteiro para a lista 2

    while(p1 != NULL && p2 != NULL) {           // enquanto as listas tiverem um proximo elemento, continue
        if(p1->reg.chave == p2->reg.chave){     // se os elementos forem iguais
            p1 = p1->prox;                      // avança ao proximo elemento  
            p2 = p2->prox;                      // avança ao proximo elemento
        }else{
            return false;
        }
    }
    if(p1 == NULL && p2 == NULL) return true;   // de os dois ponteiros pararam o laço em NULL
    else{
        return false;
    }
}


bool modificaElem(LISTA* l, REGISTRO reg, int pos) {
    if(pos < 0 || pos > tamanho(l) - 1) return false;   // verifica se a posição e permitida no intervalo da lista

    PONT end = l->inicio;                               // ponteiro para o inicio da lista
    for(int i = 0; i < pos; i++) {                      // laço até chegar no elemento que queremos modificar
        end = end->prox;                                // avança um elemento
    }
    end->reg = reg;                                     // modificando o elemento
    return true;
}