void bubble_sort_recursivo(int v[], int n) {
    if( n <= 1) return;                 // verificação do caso base

    int fim = n - 1;                    // definindo o ultimo indice do trecho a ordenar
    int aux;
    for(int i = 0; i < fim; i++) {      // compara os pares vizinhos do trecho
        if(v[i] > v[i + 1]) {           // troca das posições com uma variavel auxiliar, se estiverem fora de ordem crescente
            int aux = v[i];
            v[i] = v[i + 1];
            v[i + 1] = aux;
        }
    }
    bubble_sort_recursivo(v, n - 1);    // Chamada recursiva da função, o maior indice já está no fim, ordene os n - 1 restantes.
}