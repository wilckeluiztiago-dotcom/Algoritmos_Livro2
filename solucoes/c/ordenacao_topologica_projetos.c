#include <stdio.h>
#include <stdlib.h>

/*
 * Autor: Luiz Tiago Wilcke
 * Problema: ordenar etapas de um projeto de software com dependencias.
 */

#define N 8

static void adicionar_aresta(int grafo[N][N], int u, int v) {
    grafo[u][v] = 1;
}

int main(void) {
    int grafo[N][N] = {{0}};
    int graus[N] = {0};
    int fila[N];
    int inicio = 0;
    int fim = 0;
    int ordem[N];
    int usados = 0;
    const char *tarefas[N] = {
        "ColetaRequisitos",
        "ModelagemDados",
        "API",
        "Frontend",
        "TestesUnitarios",
        "Integracao",
        "Deploy",
        "Monitoramento",
    };

    adicionar_aresta(grafo, 0, 1);
    adicionar_aresta(grafo, 0, 2);
    adicionar_aresta(grafo, 1, 3);
    adicionar_aresta(grafo, 2, 4);
    adicionar_aresta(grafo, 3, 5);
    adicionar_aresta(grafo, 4, 5);
    adicionar_aresta(grafo, 5, 6);
    adicionar_aresta(grafo, 6, 7);

    for (int u = 0; u < N; ++u) {
        for (int v = 0; v < N; ++v) {
            if (grafo[u][v]) {
                graus[v]++;
            }
        }
    }

    for (int i = 0; i < N; ++i) {
        if (graus[i] == 0) {
            fila[fim++] = i;
        }
    }

    while (inicio < fim) {
        int u = fila[inicio++];
        ordem[usados++] = u;
        for (int v = 0; v < N; ++v) {
            if (!grafo[u][v]) {
                continue;
            }
            graus[v]--;
            if (graus[v] == 0) {
                fila[fim++] = v;
            }
        }
    }

    if (usados != N) {
        printf("O grafo de tarefas possui ciclo.\n");
        return EXIT_FAILURE;
    }

    printf("Sequencia viavel do projeto:\n");
    for (int i = 0; i < N; ++i) {
        printf("%d. %s\n", i + 1, tarefas[ordem[i]]);
    }
    return 0;
}
