#include <stdio.h>

/*
 * Autor: Luiz Tiago Wilcke
 * Problema: selecionar servicos para uma release limitada por horas de equipe.
 */

#define ITENS 6
#define CAPACIDADE 15

static int maximo(int a, int b) {
    return a > b ? a : b;
}

int main(void) {
    int esforco[ITENS] = {2, 5, 6, 4, 7, 3};
    int valor[ITENS] = {6, 14, 16, 9, 20, 7};
    const char *nomes[ITENS] = {
        "Autenticacao", "Dashboard", "BuscaSemantica",
        "Relatorios", "MotorRecomendacao", "Alertas",
    };
    int dp[ITENS + 1][CAPACIDADE + 1] = {{0}};

    for (int i = 1; i <= ITENS; ++i) {
        for (int c = 0; c <= CAPACIDADE; ++c) {
            dp[i][c] = dp[i - 1][c];
            if (esforco[i - 1] <= c) {
                int candidato = valor[i - 1] + dp[i - 1][c - esforco[i - 1]];
                dp[i][c] = maximo(dp[i][c], candidato);
            }
        }
    }

    printf("Valor maximo da release: %d\n", dp[ITENS][CAPACIDADE]);
    printf("Funcionalidades escolhidas:\n");

    int c = CAPACIDADE;
    for (int i = ITENS; i > 0; --i) {
        if (dp[i][c] != dp[i - 1][c]) {
            printf("- %s\n", nomes[i - 1]);
            c -= esforco[i - 1];
        }
    }
    return 0;
}
