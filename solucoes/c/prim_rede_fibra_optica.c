/*
 * Prim — Rede de Fibra Optica de Custo Minimo
 * Autor: Luiz Tiago Wilcke
 * Cenario: Planejamento de rede de fibra optica com Prim + min-heap.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define MAXV 20
#define MAXE 100

typedef struct { int v, w; } Aresta;
typedef struct { int dest, peso; } Adj;

static Adj adj[MAXV][MAXV];
static int grau[MAXV];

/* Min-heap simples para (custo, vertice) */
typedef struct { int custo, vertice, pai; } Item;
static Item heap[MAXE * 2];
static int heap_sz;

void heap_push(int c, int v, int p) {
    int i = heap_sz++;
    heap[i] = (Item){c, v, p};
    while (i > 0) {
        int pai = (i - 1) / 2;
        if (heap[pai].custo <= heap[i].custo) break;
        Item t = heap[pai]; heap[pai] = heap[i]; heap[i] = t;
        i = pai;
    }
}

Item heap_pop(void) {
    Item ret = heap[0];
    heap[0] = heap[--heap_sz];
    int i = 0;
    while (1) {
        int e = 2*i+1, d = 2*i+2, menor = i;
        if (e < heap_sz && heap[e].custo < heap[menor].custo) menor = e;
        if (d < heap_sz && heap[d].custo < heap[menor].custo) menor = d;
        if (menor == i) break;
        Item t = heap[i]; heap[i] = heap[menor]; heap[menor] = t;
        i = menor;
    }
    return ret;
}

int main(void) {
    const char *bairros[] = {
        "Centro", "Jd America", "Vila Nova", "Sta Clara",
        "Industrial", "Boa Vista", "Sao Jose", "Pq Flores",
        "Universitario", "Aeroporto"
    };
    int n = 10;
    int arestas[][3] = {
        {0,1,120},{0,2,85},{0,4,200},{1,2,95},{1,3,150},{1,5,110},
        {2,3,70},{2,4,130},{3,5,90},{3,6,160},{4,6,175},{4,7,140},
        {5,6,65},{5,8,105},{6,7,80},{6,8,95},{7,8,110},{7,9,135},{8,9,75}
    };
    int ne = 19;

    memset(grau, 0, sizeof(grau));
    for (int i = 0; i < ne; i++) {
        int u = arestas[i][0], v = arestas[i][1], w = arestas[i][2];
        adj[u][grau[u]++] = (Adj){v, w};
        adj[v][grau[v]++] = (Adj){u, w};
    }

    printf("=== REDE DE FIBRA OPTICA — Prim ===\n\n");

    int visitado[MAXV] = {0};
    int custo_total = 0, agm_n = 0;
    heap_sz = 0;
    heap_push(0, 0, -1);

    printf("Arestas da AGM:\n");
    while (heap_sz > 0 && agm_n < n) {
        Item it = heap_pop();
        if (visitado[it.vertice]) continue;
        visitado[it.vertice] = 1;
        custo_total += it.custo;
        if (it.pai >= 0) {
            printf("  %s <-> %s : R$%dk\n",
                   bairros[it.pai], bairros[it.vertice], it.custo);
            agm_n++;
        }
        for (int j = 0; j < grau[it.vertice]; j++) {
            Adj a = adj[it.vertice][j];
            if (!visitado[a.dest])
                heap_push(a.peso, a.dest, it.vertice);
        }
    }

    printf("\nCusto total: R$%dk\n", custo_total);
    return 0;
}
