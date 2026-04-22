#include <limits.h>
#include <stdio.h>

/*
 * Autor: Luiz Tiago Wilcke
 * Problema: maximizar a distribuicao de agua entre reservatorios.
 */

#define N 6

static int capacidade[N][N] = {
    {0, 16, 13, 0, 0, 0},
    {0, 0, 10, 12, 0, 0},
    {0, 4, 0, 0, 14, 0},
    {0, 0, 9, 0, 0, 20},
    {0, 0, 0, 7, 0, 4},
    {0, 0, 0, 0, 0, 0},
};

static int fluxo[N][N];
static int excesso[N];
static int altura[N];

static void push(int u, int v) {
    int residual = capacidade[u][v] - fluxo[u][v];
    int envio = excesso[u] < residual ? excesso[u] : residual;
    fluxo[u][v] += envio;
    fluxo[v][u] -= envio;
    excesso[u] -= envio;
    excesso[v] += envio;
}

static void relabel(int u) {
    int minimo = INT_MAX;
    for (int v = 0; v < N; ++v) {
        if (capacidade[u][v] - fluxo[u][v] > 0 && altura[v] < minimo) {
            minimo = altura[v];
        }
    }
    if (minimo < INT_MAX) {
        altura[u] = minimo + 1;
    }
}

static int vertice_ativo(int origem, int destino) {
    for (int i = 0; i < N; ++i) {
        if (i != origem && i != destino && excesso[i] > 0) {
            return i;
        }
    }
    return -1;
}

static int push_relabel(int origem, int destino) {
    altura[origem] = N;
    for (int v = 0; v < N; ++v) {
        if (capacidade[origem][v] > 0) {
            fluxo[origem][v] = capacidade[origem][v];
            fluxo[v][origem] = -fluxo[origem][v];
            excesso[v] = capacidade[origem][v];
            excesso[origem] -= capacidade[origem][v];
        }
    }

    int u;
    while ((u = vertice_ativo(origem, destino)) != -1) {
        int enviou = 0;
        for (int v = 0; v < N && excesso[u] > 0; ++v) {
            if (capacidade[u][v] - fluxo[u][v] > 0 && altura[u] == altura[v] + 1) {
                push(u, v);
                enviou = 1;
            }
        }
        if (!enviou) {
            relabel(u);
        }
    }
    return excesso[destino];
}

int main(void) {
    int maximo = push_relabel(0, 5);
    printf("Fluxo maximo de agua transportado: %d\n", maximo);
    return 0;
}
