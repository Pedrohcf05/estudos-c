#include <stdio.h>
#include <stdlib.h>

#define true 1
#define false 0

typedef int bool;

typedef struct{
    int qtd_paginas;
    char **texto_por_pagina;
} Livro;

typedef struct aux{
    Livro dado;
    struct aux *prox;
} No;



typedef struct{
    No* inicio;   // topo da pilha
} Pilha;

/* FUNÇÕES PARA PILHAS */

void inicializarPilha(Pilha* p) {
    p->inicio = NULL;
}

bool inserirLivro(Pilha* p, Livro livro ) {
    No* novo = (No*) malloc(sizeof(No));    // alocando memoria para o novo livro
    if(novo == NULL) return false;          // verificando se deu certo a alocação de memoria

    novo->dado = livro;                     // salvando o novo livro na gaveta dado
    novo->prox = p->inicio;                 // o novo livro aponta para o antigo
    p->inicio = novo;                       // o inicio aponta para o novo
    return true;

}


bool removerLivro(Pilha* p, Livro *livro) {
    if(p->inicio == NULL) return false; // verificação se a pilha esta vazia

    *livro = p->inicio->dado;           // guardando o que esta no primeiro nó e colocando na variavel chamador
    No* apagar = p->inicio;             // salvando o endereço do nó que será apado numa variavel auxiliar
    p->inicio = p->inicio->prox;        // o inicio passa a ser o segundo nó
    free(apagar);                       // libera o nó
    return true;

}


void reinicializarPilha(Pilha* p) {
    No* apagar;                         // variavel auxiliar
    No* posicao = p->inicio;            // posicao do topo da pilha

    while(posicao != NULL) {            // enquanto tiver livro, continue
        apagar = posicao;               // recebe o nó de posicao
        posicao = posicao->prox;      // avança um nó
        free(apagar);                   // libera o nó
    }
    p->inicio = NULL;                   // define o topo como NULL
    
}
