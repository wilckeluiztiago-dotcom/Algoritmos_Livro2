#include <stdio.h>
#include <stdlib.h>

/*
 * Autor: Luiz Tiago Wilcke
 * Problema: delimitar a area externa de sensores espalhados em campo.
 */

typedef struct {
    int x;
    int y;
} Ponto;

static Ponto pivor;

static int orientacao(Ponto a, Ponto b, Ponto c) {
    int valor = (b.y - a.y) * (c.x - b.x) - (b.x - a.x) * (c.y - b.y);
    if (valor == 0) {
        return 0;
    }
    return valor > 0 ? 1 : 2;
}

static int distancia2(Ponto a, Ponto b) {
    int dx = a.x - b.x;
    int dy = a.y - b.y;
    return dx * dx + dy * dy;
}

static int comparar(const void *pa, const void *pb) {
    Ponto a = *(const Ponto *)pa;
    Ponto b = *(const Ponto *)pb;
    int o = orientacao(pivor, a, b);
    if (o == 0) {
        return distancia2(pivor, a) - distancia2(pivor, b);
    }
    return o == 2 ? -1 : 1;
}

int main(void) {
    Ponto pontos[] = {{0, 3}, {2, 2}, {1, 1}, {2, 1}, {3, 0}, {0, 0}, {3, 3}};
    int n = (int)(sizeof(pontos) / sizeof(pontos[0]));
    int min = 0;

    for (int i = 1; i < n; ++i) {
        if (pontos[i].y < pontos[min].y ||
            (pontos[i].y == pontos[min].y && pontos[i].x < pontos[min].x)) {
            min = i;
        }
    }

    Ponto temp = pontos[0];
    pontos[0] = pontos[min];
    pontos[min] = temp;
    pivor = pontos[0];
    qsort(pontos + 1, (size_t)(n - 1), sizeof(Ponto), comparar);

    Ponto pilha[16];
    int topo = 0;
    pilha[topo++] = pontos[0];
    pilha[topo++] = pontos[1];
    pilha[topo++] = pontos[2];

    for (int i = 3; i < n; ++i) {
        while (topo >= 2 && orientacao(pilha[topo - 2], pilha[topo - 1], pontos[i]) != 2) {
            topo--;
        }
        pilha[topo++] = pontos[i];
    }

    printf("Fecho convexo dos sensores:\n");
    for (int i = 0; i < topo; ++i) {
        printf("(%d, %d)\n", pilha[i].x, pilha[i].y);
    }
    return 0;
}
