#include <stdio.h>

/*
 * Autor: Luiz Tiago Wilcke
 * Problema: calcular todas as menores rotas entre terminais urbanos.
 */

#define N 5
#define INF 1000000

int main(void) {
    int dist[N][N] = {
        {0, 3, INF, 7, INF},
        {8, 0, 2, INF, INF},
        {5, INF, 0, 1, 4},
        {2, INF, INF, 0, 3},
        {INF, INF, INF, INF, 0},
    };

    for (int k = 0; k < N; ++k) {
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < N; ++j) {
                if (dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                }
            }
        }
    }

    printf("Matriz final de menores tempos entre terminais:\n");
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            if (dist[i][j] >= INF) {
                printf("INF ");
            } else {
                printf("%3d ", dist[i][j]);
            }
        }
        printf("\n");
    }
    return 0;
}
