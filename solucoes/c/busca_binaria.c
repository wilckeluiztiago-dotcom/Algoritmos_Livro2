#include <stdio.h>

/**
 * Busca binária iterativa.
 */
int busca_binaria(int vetor[], int esquerda, int direita, int alvo) {
    while (esquerda <= direita) {
        int meio = esquerda + (direita - esquerda) / 2;
        
        // Verifica se o alvo está no meio
        if (vetor[meio] == alvo)
            return meio;
            
        // Se o alvo for maior, ignora a metade esquerda
        if (vetor[meio] < alvo)
            esquerda = meio + 1;
        // Se o alvo for menor, ignora a metade direita
        else
            direita = meio - 1;
    }
    // Se não for encontrado
    return -1;
}

int main() {
    int meu_vetor[] = {2, 3, 4, 10, 40};
    int tamanho = sizeof(meu_vetor) / sizeof(meu_vetor[0]);
    int elemento_procurado = 10;
    int resultado = busca_binaria(meu_vetor, 0, tamanho - 1, elemento_procurado);
    
    if (resultado != -1)
        printf("Elemento encontrado no índice %d\n", resultado);
    else
        printf("Elemento não encontrado no vetor\n");
        
    return 0;
}
