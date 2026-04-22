/*
 * GCD de Euclides — Sincronizacao de Processos
 * Autor: Luiz Tiago Wilcke
 * Cenario: Calcula intervalos otimos de sincronizacao via MDC.
 */
#include <stdio.h>

int gcd(int a, int b) {
    while (b != 0) {
        int r = a % b;
        a = b;
        b = r;
    }
    return a;
}

int lcm(int a, int b) {
    return a / gcd(a, b) * b;
}

int main(void) {
    const char *nomes[] = {
        "Monitor CPU", "Metricas", "Backup",
        "Rotacao Logs", "Health Check", "Sync Cache"
    };
    int ciclos[] = {6, 10, 15, 12, 8, 9};
    int n = 6;

    printf("=== SINCRONIZACAO DE PROCESSOS — GCD Euclides ===\n\n");

    printf("Processos e ciclos (segundos):\n");
    for (int i = 0; i < n; i++)
        printf("  %-20s a cada %ds\n", nomes[i], ciclos[i]);

    printf("\nGCD entre pares:\n");
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            printf("  GCD(%d, %d) = %d  | LCM = %d  | %s x %s\n",
                   ciclos[i], ciclos[j],
                   gcd(ciclos[i], ciclos[j]),
                   lcm(ciclos[i], ciclos[j]),
                   nomes[i], nomes[j]);

    /* GCD global */
    int g = ciclos[0];
    for (int i = 1; i < n; i++)
        g = gcd(g, ciclos[i]);
    printf("\nGCD global: %ds\n", g);
    printf("Tick otimo do scheduler: %ds\n", g);

    /* Exemplo detalhado */
    int a = 252, b = 105;
    printf("\nExemplo: GCD(%d, %d)\n", a, b);
    int ta = a, tb = b;
    while (tb != 0) {
        printf("  %d = %d x %d + %d\n", ta, ta / tb, tb, ta % tb);
        int r = ta % tb;
        ta = tb;
        tb = r;
    }
    printf("  GCD = %d\n", ta);

    return 0;
}
