#include <stdio.h>

void trocar(int *a, int *b) {
    int temporario = *a;
    *a = *b;
    *b = temporario;
}

int particionar(int vetor[], int baixo, int alto) {
    int pivo = vetor[alto]; 
    int i = (baixo - 1); 

    for (int j = baixo; j <= alto - 1; j++) {
        if (vetor[j] < pivo) {
            i++;
            trocar(&vetor[i], &vetor[j]);
        }
    }
    trocar(&vetor[i + 1], &vetor[alto]);
    return (i + 1);
}

void quick_sort(int vetor[], int baixo, int alto) {
    if (baixo < alto) {
        int indice_particao = particionar(vetor, baixo, alto);
        quick_sort(vetor, baixo, indice_particao - 1);
        quick_sort(vetor, indice_particao + 1, alto);
    }
}

int main() {
    int meu_vetor[] = {10, 7, 8, 9, 1, 5};
    int n = sizeof(meu_vetor) / sizeof(meu_vetor[0]);
    quick_sort(meu_vetor, 0, n - 1);
    printf("Vetor ordenado: ");
    for (int i = 0; i < n; i++) printf("%d ", meu_vetor[i]);
    printf("\n");
    return 0;
}
