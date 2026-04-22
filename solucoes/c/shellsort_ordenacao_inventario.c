/*
 * ShellSort — Ordenacao de Inventario de Produtos
 * Autor: Luiz Tiago Wilcke
 * Cenario: Ordena estoque por codigo SKU usando ShellSort.
 */
#include <stdio.h>
#include <string.h>

typedef struct {
    int sku;
    char nome[40];
    int quantidade;
    double preco;
} Produto;

void shellsort(Produto arr[], int n) {
    int gap, i, j;
    Produto temp;
    for (gap = n / 2; gap > 0; gap /= 2) {
        for (i = gap; i < n; i++) {
            temp = arr[i];
            for (j = i; j >= gap && arr[j - gap].sku > temp.sku; j -= gap)
                arr[j] = arr[j - gap];
            arr[j] = temp;
        }
    }
}

int main(void) {
    Produto inv[] = {
        {4521, "Parafuso M6x20",    15000, 0.12},
        {1203, "Porca Sextavada M8",  8500, 0.18},
        {7845, "Arruela Lisa 1/4",  22000, 0.05},
        {3312, "Rebite Pop 4mm",    30000, 0.08},
        {9901, "Chapa Aco 2mm",       120, 45.90},
        {2204, "Barra Roscada M10",   340, 12.50},
        {5567, "Abracadeira Nylon",  5000, 0.15},
        {6678, "Espacador Plastico", 7800, 0.22},
        {1100, "Fita Isolante 19mm",  900, 3.40},
        {8832, "Conector RJ45",      4500, 1.20},
    };
    int n = sizeof(inv) / sizeof(inv[0]);

    printf("=== INVENTARIO — ShellSort ===\n\n");
    printf("Antes da ordenacao:\n");
    printf("%-8s %-25s %8s %8s\n", "SKU", "Produto", "Qtd", "Preco");
    for (int i = 0; i < n; i++)
        printf("%-8d %-25s %8d %8.2f\n",
               inv[i].sku, inv[i].nome, inv[i].quantidade, inv[i].preco);

    shellsort(inv, n);

    printf("\nApos ordenacao por SKU:\n");
    printf("%-8s %-25s %8s %8s\n", "SKU", "Produto", "Qtd", "Preco");
    for (int i = 0; i < n; i++)
        printf("%-8d %-25s %8d %8.2f\n",
               inv[i].sku, inv[i].nome, inv[i].quantidade, inv[i].preco);

    return 0;
}
