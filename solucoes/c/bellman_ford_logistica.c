#include <limits.h>
#include <stdbool.h>
#include <stdio.h>

/*
 * Autor: Luiz Tiago Wilcke
 * Problema: encontrar o menor custo de distribuicao entre centros logisticos
 * mesmo com trechos promocionais de custo negativo.
 */

#define V 6
#define E 9

typedef struct {
    int origem;
    int destino;
    int peso;
} Aresta;

static void imprimir_caminho(int predecessores[], int vertice) {
    if (vertice == -1) {
        return;
    }
    imprimir_caminho(predecessores, predecessores[vertice]);
    printf("%d ", vertice);
}

static bool bellman_ford(Aresta arestas[], int origem) {
    int distancias[V];
    int predecessores[V];

    for (int i = 0; i < V; ++i) {
        distancias[i] = INT_MAX / 4;
        predecessores[i] = -1;
    }
    distancias[origem] = 0;

    for (int i = 0; i < V - 1; ++i) {
        bool alterou = false;
        for (int j = 0; j < E; ++j) {
            int u = arestas[j].origem;
            int v = arestas[j].destino;
            int w = arestas[j].peso;
            if (distancias[u] + w < distancias[v]) {
                distancias[v] = distancias[u] + w;
                predecessores[v] = u;
                alterou = true;
            }
        }
        if (!alterou) {
            break;
        }
    }

    for (int i = 0; i < E; ++i) {
        int u = arestas[i].origem;
        int v = arestas[i].destino;
        int w = arestas[i].peso;
        if (distancias[u] + w < distancias[v]) {
            return false;
        }
    }

    printf("Menores custos a partir do centro %d:\n", origem);
    for (int i = 0; i < V; ++i) {
        printf("Destino %d | custo = %d | rota = ", i, distancias[i]);
        imprimir_caminho(predecessores, i);
        printf("\n");
    }
    return true;
}

int main(void) {
    Aresta arestas[E] = {
        {0, 1, 7},  {0, 2, 9},  {1, 3, 3},
        {1, 4, -2}, {2, 1, 2},  {2, 4, 4},
        {3, 5, 2},  {4, 3, 5},  {4, 5, 6},
    };

    if (!bellman_ford(arestas, 0)) {
        printf("Ha ciclo negativo no planejamento logistico.\n");
    }
    return 0;
}
