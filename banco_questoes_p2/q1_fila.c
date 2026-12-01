#include <stdio.h>
#include <stdlib.h>

#define true 1
#define false 0

typedef int bool;

typedef struct{
    int idade;
    char nome[30];
    int CPF;
} Pessoa;

typedef struct{
    Pessoa pessoa;
    int DRE;
    float dinheiro;
} Aluno;

typedef struct aux{
    Aluno dado;
    struct aux *prox;
} No;

typedef struct{
    No* inicio;
    No* fim;
} Fila;


void inicializarFila(Fila* f) {
    f->inicio = NULL;
    f->fim = NULL;
}

bool inserirFila(Fila* f, Aluno aluno) {
    No* novo = (No*) malloc(sizeof(No));        // alocando memoria para o novo elemento
    if(novo == NULL) return false;              // verificando se o malloc deu certo

    novo->dado = aluno;                         // salvando o novo elemento no nó
    novo->prox = NULL;                          // o novo nó aponta para NULL

    if(f->inicio == NULL) f->inicio = novo;     // se a fila estiver vazia, o inicio aponta para o novo nó
    else{
        f->fim->prox = novo;                    // caso contrário, muda o prox dentro do no que esta no fim
    } 
    f->fim = novo;                              // move o fim para o novo ultimo elemento
    return true;
}

/* O usuário solicita a exclusao de um elemento do inicio da fila, se a fila nao estiver vazia */
bool removerFila(Fila* f, Aluno* aluno) {
    if(f->inicio == NULL) return false;     // verificando se a fila esta vazia

    *aluno = f->inicio->dado;               // guardando o que esta no primeiro no na variavel chamador
    No* apagar = f->inicio;                 // variavel auxiliar recebe o endereço do nó do inicio
    f->inicio = f->inicio->prox;            // inicio agora aponta para o segundo elemento da fila
    free(apagar);                           // libera o nó da variavel auxiliar
    if(f->inicio == NULL) f->fim = NULL;    // se o inicio for NULL o fim tambem deve ser
    return true;

}


void reinicializarFila(Fila* f) {
    No* apagar;
    
    while(f->inicio != NULL) {
        apagar = f->inicio;
        f->inicio = f->inicio->prox;
        free(apagar);

    }
    f->fim = NULL;
    
}