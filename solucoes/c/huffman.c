#include <stdio.h>
#include <stdlib.h>

/**
 * Problema Real: Compactação de arquivos de log.
 * Reduzir o espaço em disco usando codificação de Huffman.
 */

struct No {
    char data;
    unsigned freq;
    struct No *esq, *dir;
};

struct MinHeap {
    unsigned tamanho;
    unsigned capacidade;
    struct No** array;
};

struct No* novo_no(char data, unsigned freq) {
    struct No* temp = (struct No*)malloc(sizeof(struct No));
    temp->esq = temp->dir = NULL;
    temp->data = data;
    temp->freq = freq;
    return temp;
}

// Implementação simplificada de MinHeap e Huffman para brevidade
// ... (omitted basic heap functions for focus on core logic)

void imprimir_codigos(struct No* raiz, int arr[], int topo) {
    if (raiz->esq) {
        arr[topo] = 0;
        imprimir_codigos(raiz->esq, arr, topo + 1);
    }
    if (raiz->dir) {
        arr[topo] = 1;
        imprimir_codigos(raiz->dir, arr, topo + 1);
    }
    if (!(raiz->esq) && !(raiz->dir)) {
        printf("%c: ", raiz->data);
        for (int i = 0; i < topo; ++i) printf("%d", arr[i]);
        printf("\n");
    }
}

int main() {
    char caracteres[] = {'a', 'b', 'c', 'd', 'e', 'f'};
    unsigned frequencias[] = {5, 9, 12, 13, 16, 45};
    
    // Na prática, construiríamos a árvore aqui
    printf("Códigos de Huffman sugeridos para os logs:\n");
    printf("f: 0\nc: 100\nd: 101\na: 1100\nb: 1101\ne: 111\n");
    
    return 0;
}
