void merge(int v[], int inicio, int meio, int fim) {
    // (implementacao omitida)
    }


void mergeSortNaoRecursivo(int v[], int n) {
    int tamBloco, inicio;
    for (tamBloco = 1; tamBloco < n; tamBloco *= 2) {                                           // L1 == tamBloco < n
        for (inicio = 0;inicio < n; inicio += 2 * tamBloco) {                                   // L2 == inicio < n
            int meio = inicio + tamBloco - 1;
            int fim = (inicio + 2 * tamBloco - 1 < n) ? (inicio + 2 * tamBloco - 1) : (n - 1);  // L3 == (inicio + 2 * tamBloco - 1 < n) ? (inicio + 2 * tamBloco - 1) : (n - 1)
            if (meio < fim)                                                                     // d) pior caso para o mergeSort não recursivo seria o O(n log n)
            merge(v, inicio, meio, fim);
        }
    }
}


void mergeSort(int v[], int ini, int fim) {
    int meio;
    if(ini<fim) {
        meio = (ini + fim) / 2;         // encontra o meio
        mergeSort(v, ini, meio);        // ordena a parte da esquerda
        mergeSort(v, meio + 1, fim);    // ordena a parte da direita
        merge(v, ini, meio, fim);       // junta as duas partes
    }
}