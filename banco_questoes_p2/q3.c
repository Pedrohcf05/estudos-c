#include <stdio.h>


/* VERSÃO TRADICIONAL */
void bubbleSort(int v[], int n) {
    for(int i = 0; i < n - 1; i++) {
        for(int j = 0; j < n - 1 - i; j++) {
            if(v[j] > v[j + 1]){
                int aux = v[j];
                v[j] = v[j + 1];
                v[j + 1] = aux;
        }
    }
}
}


/* VERSÃO OTIMIZADA */
void bubbleSort(int v[], int n) {
    for(int i = 0; i < n - 1; i++) {
        int trocou = 0;
        for(int j = 0; j < n - 1 - i; j++) {
            if(v[j] > v[j + 1]){
                int aux = v[j];
                v[j] = v[j + 1];
                v[j + 1] = aux;
                trocou = 1;
            }
        }
            if(trocou == 0){
            break;
        }
    }
}

