// intercala o trecho v[inicio...meio-1] com v[meio...fim-1]
    void intercala(int inicio, int meio, int fim, int v[]);
    
    void merge_sort_iterativo(int v[], int n){
        int tamanho_bloco = 1; // tamanho dos blocos ja ordenados
        while (tamanho_bloco < n) {
            int inicio = 0; // inicio do par de blocos a intercalar
            while (inicio + tamanho_bloco < n ) {
                int meio = inicio + tamanho_bloco;
                int fim = meio + tamanho_bloco;
                if (fim > n) {
                    fim = n; // nao ultrapassar o fim do vetor
                }
                intercala(inicio, meio, fim, v);
                inicio = inicio + 2 * tamanho_bloco; // proximo par de blocos
            }
            tamanho_bloco += tamanho_bloco;
        }
    }