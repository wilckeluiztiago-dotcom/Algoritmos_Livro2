#include <stdbool.h>
#include <stdio.h>

/*
 * Autor: Luiz Tiago Wilcke
 * Problema: detectar componentes fortemente conexas em modulos de um sistema.
 */

#define N 8

static int indice = 0;
static int pilha[N];
static int topo = -1;
static int ids[N];
static int low[N];
static bool na_pilha[N];

static void push(int valor) {
    pilha[++topo] = valor;
}

static int pop(void) {
    return pilha[topo--];
}

static void strong_connect(int grafo[N][N], int u, const char *nomes[]) {
    ids[u] = indice;
    low[u] = indice;
    indice++;
    push(u);
    na_pilha[u] = true;

    for (int v = 0; v < N; ++v) {
        if (!grafo[u][v]) {
            continue;
        }
        if (ids[v] == -1) {
            strong_connect(grafo, v, nomes);
            if (low[v] < low[u]) {
                low[u] = low[v];
            }
        } else if (na_pilha[v] && ids[v] < low[u]) {
            low[u] = ids[v];
        }
    }

    if (low[u] == ids[u]) {
        printf("Componente fortemente conexa: ");
        while (true) {
            int v = pop();
            na_pilha[v] = false;
            printf("%s ", nomes[v]);
            if (v == u) {
                break;
            }
        }
        printf("\n");
    }
}

int main(void) {
    int grafo[N][N] = {{0}};
    const char *nomes[N] = {
        "Auth", "Billing", "Catalogo", "Busca",
        "Cache", "Gateway", "Notificacao", "Relatorios",
    };

    grafo[0][1] = 1;
    grafo[1][2] = 1;
    grafo[2][0] = 1;
    grafo[2][3] = 1;
    grafo[3][4] = 1;
    grafo[4][3] = 1;
    grafo[4][5] = 1;
    grafo[5][6] = 1;
    grafo[6][7] = 1;

    for (int i = 0; i < N; ++i) {
        ids[i] = -1;
        low[i] = -1;
        na_pilha[i] = false;
    }

    for (int i = 0; i < N; ++i) {
        if (ids[i] == -1) {
            strong_connect(grafo, i, nomes);
        }
    }
    return 0;
}
