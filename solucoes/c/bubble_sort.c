#include <stdio.h>

/**
 * Bubble Sort com contagem de inversões.
 */
int bubble_sort(int vetor[], int tamanho) {
    int total_inversoes = 0;
    int i, j, temporario;
    for (i = 0; i < tamanho - 1; i++) {
        for (j = 0; j < tamanho - i - 1; j++) {
            if (vetor[j] > vetor[j + 1]) {
                temporario = vetor[j];
                vetor[j] = vetor[j + 1];
                vetor[j + 1] = temporario;
                total_inversoes++;
            }
        }
    }
    return total_inversoes;
}

int main() {
    int meu_vetor[] = {64, 34, 25, 12, 22, 11, 90};
    int n = sizeof(meu_vetor) / sizeof(meu_vetor[0]);
    int resultado = bubble_sort(meu_vetor, n);
    
    printf("Vetor ordenado: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", meu_vetor[i]);
    }
    printf("\nTotal de inversões: %d\n", resultado);
    return 0;
}
