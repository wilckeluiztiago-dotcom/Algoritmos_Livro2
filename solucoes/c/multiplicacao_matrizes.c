#include <stdio.h>

/**
 * Multiplicação de matrizes 2x2.
 * Problema Real: Transformação linear em computação gráfica 2D.
 */
void multiplicar_matrizes(int matriz_a[2][2], int matriz_b[2][2], int resultado[2][2]) {
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            resultado[i][j] = 0;
            for (int k = 0; k < 2; k++) {
                resultado[i][j] += matriz_a[i][k] * matriz_b[k][j];
            }
        }
    }
}

int main() {
    int escala[2][2] = {{2, 0}, {0, 2}};
    int ponto[2][2] = {{10, 0}, {20, 0}}; // Pontos representados em colunas
    int resultado[2][2];
    
    multiplicar_matrizes(escala, ponto, resultado);
    
    printf("Coordenadas transformadas:\n");
    for (int i = 0; i < 2; i++) {
        printf("Eixo %d: %d\n", i, resultado[i][0]);
    }
    return 0;
}
