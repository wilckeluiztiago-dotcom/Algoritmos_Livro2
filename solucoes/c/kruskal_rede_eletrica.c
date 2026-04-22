/*
 * Kruskal — Rede Eletrica Interconectando Cidades
 * Autor: Luiz Tiago Wilcke
 * Cenario: Rede eletrica regional com custo minimo (Kruskal + Union-Find).
 */
#include <stdio.h>
#include <stdlib.h>

#define MAXV 20
#define MAXE 50

typedef struct { int u, v, w; } Aresta;

int pai[MAXV], rnk[MAXV];

void make_set(int n) {
    for (int i = 0; i < n; i++) { pai[i] = i; rnk[i] = 0; }
}

int find(int x) {
    if (pai[x] != x) pai[x] = find(pai[x]);
    return pai[x];
}

int unite(int x, int y) {
    int rx = find(x), ry = find(y);
    if (rx == ry) return 0;
    if (rnk[rx] < rnk[ry]) { int t = rx; rx = ry; ry = t; }
    pai[ry] = rx;
    if (rnk[rx] == rnk[ry]) rnk[rx]++;
    return 1;
}

int cmp_aresta(const void *a, const void *b) {
    return ((Aresta*)a)->w - ((Aresta*)b)->w;
}

int main(void) {
    const char *cidades[] = {
        "Joinville", "Florianopolis", "Blumenau", "Chapeco",
        "Criciuma", "Lages", "Jaragua", "Itajai",
        "Tubarao", "Bal.Camboriu"
    };
    int n = 10;

    Aresta arestas[] = {
        {0,1,180},{0,2,95},{0,6,40},{0,7,110},{1,4,195},
        {1,7,85},{1,9,70},{2,3,310},{2,5,220},{2,6,55},
        {2,7,65},{3,5,175},{4,5,250},{4,8,60},{5,8,140},
        {6,7,75},{7,9,25},{8,1,210},{9,1,70}
    };
    int ne = 19;

    printf("=== REDE ELETRICA — Kruskal ===\n\n");

    qsort(arestas, ne, sizeof(Aresta), cmp_aresta);
    make_set(n);

    int custo = 0, agm_n = 0;
    printf("Linhas de transmissao selecionadas:\n");
    for (int i = 0; i < ne && agm_n < n - 1; i++) {
        if (unite(arestas[i].u, arestas[i].v)) {
            printf("  %s <-> %s : R$%dM\n",
                   cidades[arestas[i].u], cidades[arestas[i].v], arestas[i].w);
            custo += arestas[i].w;
            agm_n++;
        }
    }
    printf("\nCusto total: R$%dM (%d conexoes)\n", custo, agm_n);
    return 0;
}
