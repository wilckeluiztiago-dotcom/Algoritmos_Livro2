/*
 * Kadane — Lucro Maximo em Acoes
 * Autor: Luiz Tiago Wilcke
 * Cenario: Encontrar periodo continuo de maior ganho em variacoes de acoes.
 */
#include <stdio.h>

typedef struct { double soma; int inicio, fim; } Resultado;

Resultado kadane(double arr[], int n) {
    Resultado r;
    double max_atual = arr[0], max_global = arr[0];
    int ini = 0, fim = 0, temp_ini = 0;

    for (int i = 1; i < n; i++) {
        if (arr[i] > max_atual + arr[i]) {
            max_atual = arr[i];
            temp_ini = i;
        } else {
            max_atual += arr[i];
        }
        if (max_atual > max_global) {
            max_global = max_atual;
            ini = temp_ini;
            fim = i;
        }
    }
    r.soma = max_global;
    r.inicio = ini;
    r.fim = fim;
    return r;
}

int main(void) {
    printf("=== LUCRO MAXIMO EM ACOES — Kadane ===\n\n");

    double petr4[] = {1.20, -0.50, 2.30, -1.10, 0.80, 3.50,
                      -0.20, 1.80, -4.50, 2.10, 0.90, -0.30,
                      1.50, 2.20, -0.80, 0.60, -3.20, 1.40,
                      0.50, -0.10};
    int n = 20;
    double preco_base = 28.50;

    printf("PETR4 — Petrobras PN (preco base: R$%.2f)\n", preco_base);
    printf("Variacoes diarias (R$/acao):\n  ");
    for (int i = 0; i < n; i++)
        printf("%+.2f ", petr4[i]);
    printf("\n\n");

    Resultado r = kadane(petr4, n);

    printf("Melhor periodo continuo:\n");
    printf("  Inicio: dia %d | Fim: dia %d\n", r.inicio + 1, r.fim + 1);
    printf("  Duracao: %d pregoes\n", r.fim - r.inicio + 1);
    printf("  Ganho: R$%+.2f/acao\n", r.soma);
    printf("  Retorno: %+.2f%%\n", (r.soma / preco_base) * 100.0);

    int qtd = (int)(10000.0 / preco_base);
    printf("\n  Investindo R$10.000:\n");
    printf("    Acoes: %d | Lucro: R$%.2f\n", qtd, qtd * r.soma);

    return 0;
}
