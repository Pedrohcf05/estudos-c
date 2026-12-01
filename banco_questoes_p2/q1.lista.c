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

typedef struct aux{
    Pessoa pessoa;      // aqui o campo se chama 'pessoa', e não 'dado'
    struct aux *prox;
} No;

typedef struct{
    No* inicio;
    No* fim;
} Lista;


void inicializarLista(Lista* l) {
    l->inicio = NULL;
    l->fim = NULL;
}


No* buscarCpf(Lista* l, int cpf) {
    No* posicao = l->inicio;

    while(posicao != NULL && posicao->pessoa.CPF != cpf) {
        posicao = posicao->prox;
    }
    return posicao;

}


int tamanho(Lista* l) {
    No* p = l->inicio;
    int tam = 0;

    while(p != NULL) {
        tam++;
        p = p->prox;
    }
    return tam;
}


bool insereLista(Lista* l, Pessoa pessoa, int pos) {
    if(pos < 0 || pos > tamanho(l)) return false;   // verifica se a posicao e permitida na lista
    No* novo = (No*) malloc(sizeof(No));            // aloca memoria para o novo elemento
    if(novo == NULL) return false;                  // verifica se a alocação deu certo

    novo->pessoa = pessoa;                          // guarda o elemento na nova variavel
    No* p;
    if(pos == 0){
        novo->prox = l->inicio;                     // o novo elemento aponta para o primeiro
        l->inicio = novo;                           // o inicio aponta para o novo elemento
    }else{
        p = l->inicio;                              // p recebe o endereço do primeiro elemento
        for(int i = 0; i < pos - 1; i++) {          // laço para encontrar a posição anterior onde queremos colocar o novo elemento
            p = p->prox;                            // avança um elemento
        }
        novo->prox = p->prox;               // o novo aponta para o sucessor
        p->prox = novo;                     // o anterior aponta para o novo
    }

    if(novo->prox == NULL) l->fim = novo; 
    return true;
}


bool removerLista(Lista* l, int pos) {
    if(pos < 0 || pos > tamanho(l) - 1) return false;

    No* p;
    No* apagar;
    if(pos == 0) {                          // se for para retirar o primeiro elemento
        apagar = l->inicio;                 // apagar recebe o endereço do primeiro elemento
        l->inicio = apagar->prox; 
        if(l->inicio == NULL) l->fim = NULL;          // o inicio aponta para o sucessor do primeiro elemento
    }else{
        p = l->inicio;                      // p recebe o endereço do primeiro elemento
        for(int i = 0; i < pos - 1; i++) {  // laço para ir ate o endereço do elemento anterior a ser removido
            p = p->prox;                    // avança um elemento
        }
        apagar = p->prox;                   // apagar recebe o endereço do elemento a ser removido
        p->prox = apagar->prox;  
        if(apagar == l->fim) l->fim = p;            // o antecessor a esse elemento aponta para o sucessor do removido
        
    }
    
    free(apagar);                           // libera o nó a ser removido
    return true;
}