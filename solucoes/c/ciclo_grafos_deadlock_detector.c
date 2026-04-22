/*
 * Deteccao de Ciclos — Detector de Deadlock
 * Autor: Luiz Tiago Wilcke
 * Cenario: DFS com coloracao para detectar deadlocks em processos.
 */
#include <stdio.h>

#define MAXV 10
#define MAXE 20

enum Cor { BRANCO, CINZA, PRETO };

int adj[MAXV][MAXE], grau[MAXV];
int cor[MAXV];
int tem_ciclo;

void dfs(int u) {
    cor[u] = CINZA;
    for (int i = 0; i < grau[u]; i++) {
        int v = adj[u][i];
        if (cor[v] == CINZA) {
            tem_ciclo = 1;
            return;
        }
        if (cor[v] == BRANCO) {
            dfs(v);
            if (tem_ciclo) return;
        }
    }
    cor[u] = PRETO;
}

int detectar_ciclo(int n) {
    tem_ciclo = 0;
    for (int i = 0; i < n; i++) cor[i] = BRANCO;
    for (int i = 0; i < n; i++) {
        if (cor[i] == BRANCO) {
            dfs(i);
            if (tem_ciclo) return 1;
        }
    }
    return 0;
}

int main(void) {
    const char *procs[] = {
        "apache2", "mysql", "python3", "node",
        "postgres", "redis", "nginx", "java"
    };
    int n = 8;

    printf("=== DETECTOR DE DEADLOCK — Ciclos (DFS) ===\n\n");

    /* Cenario 1: COM ciclo 0->1->2->3->0 */
    for (int i = 0; i < n; i++) grau[i] = 0;
    int esperas1[][2] = {{0,1},{1,2},{2,3},{3,0},{4,5},{6,7}};
    int ne1 = 6;
    for (int i = 0; i < ne1; i++) {
        int u = esperas1[i][0], v = esperas1[i][1];
        adj[u][grau[u]++] = v;
    }

    printf("Cenario 1 (com ciclo):\n");
    for (int i = 0; i < ne1; i++)
        printf("  %s espera %s\n", procs[esperas1[i][0]], procs[esperas1[i][1]]);

    if (detectar_ciclo(n))
        printf("  DEADLOCK DETECTADO!\n");
    else
        printf("  Sistema seguro.\n");

    /* Cenario 2: SEM ciclo */
    for (int i = 0; i < n; i++) grau[i] = 0;
    int esperas2[][2] = {{0,1},{1,2},{2,4},{3,5},{6,7}};
    int ne2 = 5;
    for (int i = 0; i < ne2; i++) {
        int u = esperas2[i][0], v = esperas2[i][1];
        adj[u][grau[u]++] = v;
    }

    printf("\nCenario 2 (sem ciclo):\n");
    for (int i = 0; i < ne2; i++)
        printf("  %s espera %s\n", procs[esperas2[i][0]], procs[esperas2[i][1]]);

    if (detectar_ciclo(n))
        printf("  DEADLOCK DETECTADO!\n");
    else
        printf("  Sistema seguro.\n");

    return 0;
}
