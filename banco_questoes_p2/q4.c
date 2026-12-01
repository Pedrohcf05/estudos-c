void insertionSortRec(int v[], int n) {
    if (n <= 1)                                                 // L1, se n for negativo, ou n = 0 ou n = 1 o codigo para
        return;
    // Ordena os n - 1 primeiros elementos
    insertionSortRec(v, n - 1);                                 // L2, n - 1 para ordenar os elementos pedidos

    int ultimo = v[n - 1];
    int j = n - 2;

    // Move os elementos maiores que ’ultimo’ para frente
    while (j >= 0 && v[j] > ultimo) {                           // L3, j >= 0 para acessar o ultimo termo, se fosse so j > 0 nao acessaria o ultimo termo
        v[j + 1] = v[j];
        j--;
    }

    // Insere o ultimo elemento na posicao correta
    v[j + 1] = ultimo;                                          //L4, j + 1, pois quando j sai do laço de repetição ele sai negativo e nao temos posição negativa no array, então
                                                                // somamos 1 ao j para ele acessar a posição 0.
}