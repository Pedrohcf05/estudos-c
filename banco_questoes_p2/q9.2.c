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
    No* novo = (No*) malloc(sizeof(No));
    if(novo == NULL) return 0;            // verificacao do malloc

    novo->time = s;                     // o campo time do novo elemento guarda a seleção escolhida pelo usuário
    novo->prox = NULL;                  // o novo elemento aponta para seu sucessor que no caso é null

    if(f->inicio == NULL) {             // se a fila estiver vazia
        f->inicio = novo;               // o inicio aponta para o novo elemento

    }else{                              // caso contrário
        f->fim->prox = novo;            // o atual ultimo elemento aponta para o novo
        
    }
    f->fim = novo;                      // o fim passa a ser o novo elemento
    return 1;
}

int removerSelecao(Fila *f, Pontuacao *v) {
    if(f->inicio == NULL) return 0;

    strcpy(v->nome, f->inicio->time.nome);
    v->pontos = (f->inicio->time.vitorias * 3) + f->inicio->time.empates;
    No* apagar = f->inicio;
    f->inicio = f->inicio->prox;
    free(apagar);
    if(f->inicio == NULL) f->fim = NULL;
    return 1;
}

void carregarPontuacao(Fila* f, Pontuacao* v) {
    int n;
    printf("Selecoes em ordem de remocao da fila\n");

    while(removerSelecao(f, (v + n))) {
        printf("%s - %d pontos\n", (v + n)->nome, (v + n)->pontos);
        n++;
    }

    sort(v, n);

    printf("Selecoes em ordem determinada por sort\n");
    for(int i = 0; i < n; i++) {
         printf("%s - %d pontos\n", (v + i)->nome, (v + i)->pontos);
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
        int ret = inserirSelecao(&f,s);
        if(ret==0) printf("Erro ao tentar inserir selecao na fila.");
    }
    Pontuacao *v=(Pontuacao *)malloc(sizeof(Pontuacao)*n);
    if (v==NULL){ printf("Erro de alocacao\n"); return 1; }
    carregarPontuacao(&f,v);
    free(v);
    return 0;
}