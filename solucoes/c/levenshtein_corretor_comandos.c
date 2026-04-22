#include <stdio.h>
#include <string.h>

/*
 * Autor: Luiz Tiago Wilcke
 * Problema: estimar a distancia de edicao entre comandos digitados.
 */

#define MAX 128

static int minimo3(int a, int b, int c) {
    int m = a < b ? a : b;
    return m < c ? m : c;
}

int main(void) {
    char origem[] = "deployservico";
    char destino[] = "deployservice";
    int n = (int)strlen(origem);
    int m = (int)strlen(destino);
    int dp[MAX][MAX];

    for (int i = 0; i <= n; ++i) {
        dp[i][0] = i;
    }
    for (int j = 0; j <= m; ++j) {
        dp[0][j] = j;
    }

    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            int custo = origem[i - 1] == destino[j - 1] ? 0 : 1;
            dp[i][j] = minimo3(
                dp[i - 1][j] + 1,
                dp[i][j - 1] + 1,
                dp[i - 1][j - 1] + custo
            );
        }
    }

    printf("Distancia de edicao entre '%s' e '%s': %d\n", origem, destino, dp[n][m]);
    return 0;
}
