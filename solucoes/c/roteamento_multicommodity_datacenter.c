#include <float.h>
#include <stdio.h>

/*
 * Autor: Luiz Tiago Wilcke
 * Problema: distribuir trafego de multiplos servicos em um backbone pequeno.
 */

#define N 6
#define K 3
#define CAMINHOS 2

typedef struct {
    int vertices[5];
    int tamanho;
} Caminho;

typedef struct {
    int origem;
    int destino;
    double demanda;
} Commodity;

static double capacidade[N][N] = {
    {0, 8, 7, 0, 0, 0},
    {0, 0, 3, 5, 0, 0},
    {0, 0, 0, 2, 6, 0},
    {0, 0, 0, 0, 0, 7},
    {0, 0, 0, 2, 0, 8},
    {0, 0, 0, 0, 0, 0},
};

static double custo[N][N] = {
    {0, 2, 3, 0, 0, 0},
    {0, 0, 1, 2, 0, 0},
    {0, 0, 0, 2, 1, 0},
    {0, 0, 0, 0, 0, 2},
    {0, 0, 0, 1, 0, 1},
    {0, 0, 0, 0, 0, 0},
};

static Caminho candidatos[K][CAMINHOS] = {
    {{{0, 1, 3, 5}, 4}, {{0, 2, 4, 5}, 4}},
    {{{1, 3, 5}, 3}, {{1, 2, 4, 5}, 4}},
    {{{2, 4, 5}, 3}, {{2, 3, 5}, 3}},
};

static Commodity commodities[K] = {
    {0, 5, 4.0},
    {1, 5, 3.0},
    {2, 5, 2.0},
};

static double custo_caminho(Caminho caminho) {
    double total = 0.0;
    for (int i = 0; i < caminho.tamanho - 1; ++i) {
        total += custo[caminho.vertices[i]][caminho.vertices[i + 1]];
    }
    return total;
}

static double gargalo(Caminho caminho) {
    double limite = DBL_MAX;
    for (int i = 0; i < caminho.tamanho - 1; ++i) {
        double cap = capacidade[caminho.vertices[i]][caminho.vertices[i + 1]];
        if (cap < limite) {
            limite = cap;
        }
    }
    return limite;
}

int main(void) {
    double carga[N][N] = {{0}};
    double custo_total = 0.0;

    for (int k = 0; k < K; ++k) {
        double restante = commodities[k].demanda;
        printf("Commodity %d (%d -> %d):\n", k + 1, commodities[k].origem, commodities[k].destino);

        for (int c = 0; c < CAMINHOS && restante > 0.0001; ++c) {
            Caminho caminho = candidatos[k][c];
            double livre = gargalo(caminho);
            for (int i = 0; i < caminho.tamanho - 1; ++i) {
                int u = caminho.vertices[i];
                int v = caminho.vertices[i + 1];
                double sobra = capacidade[u][v] - carga[u][v];
                if (sobra < livre) {
                    livre = sobra;
                }
            }

            if (livre <= 0.0001) {
                continue;
            }

            double enviado = restante < livre ? restante : livre;
            restante -= enviado;
            custo_total += enviado * custo_caminho(caminho);

            printf("  %.2f unidades pelo caminho ", enviado);
            for (int i = 0; i < caminho.tamanho; ++i) {
                printf("%d%s", caminho.vertices[i], i + 1 == caminho.tamanho ? "" : "->");
            }
            printf("\n");

            for (int i = 0; i < caminho.tamanho - 1; ++i) {
                int u = caminho.vertices[i];
                int v = caminho.vertices[i + 1];
                carga[u][v] += enviado;
            }
        }

        if (restante > 0.0001) {
            printf("  Demanda residual nao atendida: %.2f\n", restante);
        }
    }

    printf("Custo total aproximado: %.2f\n", custo_total);
    return 0;
}
