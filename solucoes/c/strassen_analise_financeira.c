#include <stdio.h>

/*
 * Autor: Luiz Tiago Wilcke
 * Problema: combinar matrizes de risco e retorno em uma carteira compacta.
 */

#define N 2

static void strassen_2x2(int a[N][N], int b[N][N], int c[N][N]) {
    int p1, p2, p3, p4, p5, p6, p7;
    p1 = (a[0][0] + a[1][1]) * (b[0][0] + b[1][1]);
    p2 = (a[1][0] + a[1][1]) * b[0][0];
    p3 = a[0][0] * (b[0][1] - b[1][1]);
    p4 = a[1][1] * (b[1][0] - b[0][0]);
    p5 = (a[0][0] + a[0][1]) * b[1][1];
    p6 = (a[1][0] - a[0][0]) * (b[0][0] + b[0][1]);
    p7 = (a[0][1] - a[1][1]) * (b[1][0] + b[1][1]);

    c[0][0] = p1 + p4 - p5 + p7;
    c[0][1] = p3 + p5;
    c[1][0] = p2 + p4;
    c[1][1] = p1 - p2 + p3 + p6;
}

int main(void) {
    int risco[N][N] = {{4, 2}, {1, 3}};
    int exposicao[N][N] = {{5, 1}, {2, 6}};
    int resultado[N][N];

    strassen_2x2(risco, exposicao, resultado);

    printf("Matriz combinada de risco x exposicao:\n");
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            printf("%d ", resultado[i][j]);
        }
        printf("\n");
    }
    return 0;
}
