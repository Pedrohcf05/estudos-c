#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char nome[30];
    int vitorias;
    int empates;
} Selecao;

typedef struct No {
    Selecao time;
    struct No *prox;
} No;

typedef struct {
    No *inicio;
    No *fim;
} Fila;

typedef struct {
    char nome[30];
    int pontos;
} Pontuacao;

void sort(Pontuacao *v, int n) {
    int i, j, m;
    for (i=0; i<n-1; i++) {
        m = i;
        for (j=i+1; j<n; j++)
            if ((v+j)->pontos > (v+m)->pontos)
                m=j;
        if (m!=i) {
            Pontuacao temp=*(v+i);
            *(v+i)=*(v+m);
            *(v+m)=temp;
        }
    }
}


void inicializarFila(Fila *f) {
    f->inicio=NULL;
    f->fim=NULL;
}

int inserirSelecao(Fila* f, Selecao s) {
    No *novo = (No*) malloc(sizeof(No));    // alocando memória para o novo elemento
    if(novo == NULL) return 0;              // verificando se o malloc deu certo

    novo->time = s;                         // guardando o novo termo na nova variável
    novo->prox = NULL;                      // o proximo elemento apontado por novo é NULL

    if(f->inicio == NULL) {                 // se a fila estiver vazia
        f->inicio = novo;                   // o inicio aponta para o novo elemento
    }else{                                  // Caso contrário
        f->fim->prox = novo;                // o atual ultimo elemento começa a apontar para o novo
    }
    f->fim = novo;                          // e o novo elemento vira o ultimo
    return 1;
}

int removerSelecao(Fila* f, Pontuacao* v) {
    if(f->inicio == NULL) return 0;                                     // Verifica se a fila está vazia
    
    strcpy(v->nome, f->inicio->time.nome);                              // Copia o nome do time para a posição nome dentro do vetor v
    No *apagar = f->inicio;                                             // Ponteiro auxiliar para apagar o primeiro time da fila
    f->inicio = f->inicio->prox;                                        // o segundo elemento passa a se tornar o primeiro
    v->pontos = (apagar->time.vitorias * 3) + (apagar->time.empates);   // fazendo a conta dos pontos e guardando na posição pontos dentro do vetor v
    free(apagar);                                                       // libera memoria do time removido
    if(f->inicio == NULL) f->fim = NULL;                                // se a lista ficar vazia o fim passa a ser NULL
    return 1;
    
}

void carregarPontuacao(Fila* f, Pontuacao* v) {
    printf("Selecoes em ordem de remocao da fila:\n");
    int n = 0;
    while(removerSelecao(f, (v + n))) {                             // Enquanto conseguir remover selecoes, continue
        printf("%s - %d pontos\n", (v + n)->nome, (v + n)->pontos); // exibe o nome e os pontos da selecao removida
        n++;
    }

    sort(v, n);                                                     // usa a função sort para ordenar as selecoes dentro do array v

    printf("Selecoes em ordem determinada por sort:\n");
    for(int i = 0; i < n; i++){                                     // laço para exibir todas as selecoes dentro do array v
        printf("%s - %d pontos\n",(v + i)->nome, (v + i)->pontos);  // exibe todas as selecoes ja ordenadas dentro do array v
    }

    
}

int main() {
    int n, i, total;
    Selecao s;
    Fila f;
    inicializarFila(&f);
    printf("Quantas selecoes deseja cadastrar? ");
    scanf("%d", &n);
    for (i=0; i<n; i++) {
        printf("Nome da selecao: ");
        getchar();
        gets(s.nome);
        printf("Vitorias e Empates: ");
        scanf("%d %d", &s.vitorias, &s.empates);
        int ret=inserirSelecao(&f,s);
        if(ret==0) printf("Erro ao tentar inserir selecao na fila.");
    }
    Pontuacao *v=(Pontuacao *)malloc(sizeof(Pontuacao)*n);
    if (v==NULL){ printf("Erro de alocacao\n"); return 1; }
    carregarPontuacao(&f,v);
    free(v);
    return 0;
}