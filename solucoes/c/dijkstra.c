#include <stdio.h>
#include <limits.h>
#include <stdbool.h>

#define V 9

/**
 * Problema Real: Otimização de entrega em uma cidade.
 * Encontrar o caminho mais curto entre centros de distribuição.
 */

int distancia_minima(int distancias[], bool conjunto_caminho_curto[]) {
    int min = INT_MAX, indice_min;
    for (int v = 0; v < V; v++)
        if (conjunto_caminho_curto[v] == false && distancias[v] <= min)
            min = distancias[v], indice_min = v;
    return indice_min;
}

void imprimir_solucao(int distancias[]) {
    printf("Centro de Distribuição \t Distância da Origem\n");
    for (int i = 0; i < V; i++)
        printf("%d \t\t\t %d\n", i, distancias[i]);
}

void dijkstra(int grafo[V][V], int origem) {
    int distancias[V];
    bool conjunto_caminho_curto[V];

    for (int i = 0; i < V; i++)
        distancias[i] = INT_MAX, conjunto_caminho_curto[i] = false;

    distancias[origem] = 0;

    for (int contador = 0; contador < V - 1; contador++) {
        int u = distancia_minima(distancias, conjunto_caminho_curto);
        conjunto_caminho_curto[u] = true;

        for (int v = 0; v < V; v++)
            if (!conjunto_caminho_curto[v] && grafo[u][v] && distancias[u] != INT_MAX
                && distancias[u] + grafo[u][v] < distancias[v])
                distancias[v] = distancias[u] + grafo[u][v];
    }

    imprimir_solucao(distancias);
}

int main() {
    int grafo[V][V] = { { 0, 4, 0, 0, 0, 0, 0, 8, 0 },
                        { 4, 0, 8, 0, 0, 0, 0, 11, 0 },
                        { 0, 8, 0, 7, 0, 4, 0, 0, 2 },
                        { 0, 0, 7, 0, 9, 14, 0, 0, 0 },
                        { 0, 0, 0, 9, 0, 10, 0, 0, 0 },
                        { 0, 0, 4, 14, 10, 0, 2, 0, 0 },
                        { 0, 0, 0, 0, 0, 2, 0, 1, 6 },
                        { 8, 11, 0, 0, 0, 0, 1, 0, 7 },
                        { 0, 0, 2, 0, 0, 0, 6, 7, 0 } };

    dijkstra(grafo, 0);

    return 0;
}
