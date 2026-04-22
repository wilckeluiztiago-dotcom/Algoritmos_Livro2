/*
 * Coin Change — Caixa Eletronico
 * Autor: Luiz Tiago Wilcke
 * Cenario: Calculo de cedulas minimas para saque em ATM.
 */
#include <stdio.h>
#include <limits.h>

#define MAX_VALOR 200001

int dp[MAX_VALOR];
int escolha[MAX_VALOR];

int coin_change(int denoms[], int k, int valor) {
    dp[0] = 0;
    for (int v = 1; v <= valor; v++) {
        dp[v] = INT_MAX;
        escolha[v] = -1;
        for (int j = 0; j < k; j++) {
            if (denoms[j] <= v && dp[v - denoms[j]] != INT_MAX
                && dp[v - denoms[j]] + 1 < dp[v]) {
                dp[v] = dp[v - denoms[j]] + 1;
                escolha[v] = j;
            }
        }
    }
    return dp[valor] == INT_MAX ? -1 : dp[valor];
}

int main(void) {
    /* Cedulas em centavos */
    int denoms[] = {20000, 10000, 5000, 2000, 1000, 500, 200, 100, 50, 25, 10, 5};
    const char *nomes[] = {
        "R$200", "R$100", "R$50", "R$20", "R$10", "R$5",
        "R$2", "R$1", "R$0.50", "R$0.25", "R$0.10", "R$0.05"
    };
    int k = 12;

    double valores[] = {187.50, 345.75, 89.30, 1250.00, 42.55};
    int nv = 5;

    printf("=== CAIXA ELETRONICO — Coin Change (PD) ===\n\n");

    for (int t = 0; t < nv; t++) {
        int centavos = (int)(valores[t] * 100 + 0.5);
        printf("Saque: R$%.2f\n", valores[t]);

        int qtd = coin_change(denoms, k, centavos);
        if (qtd == -1) {
            printf("  Impossivel dispensar.\n\n");
            continue;
        }
        printf("  Cedulas/moedas: %d\n", qtd);

        /* Reconstruir */
        int v = centavos;
        int contagem[12] = {0};
        while (v > 0) {
            contagem[escolha[v]]++;
            v -= denoms[escolha[v]];
        }
        for (int j = 0; j < k; j++) {
            if (contagem[j] > 0)
                printf("    %dx %-8s = R$%.2f\n",
                       contagem[j], nomes[j],
                       contagem[j] * denoms[j] / 100.0);
        }
        printf("\n");
    }
    return 0;
}
