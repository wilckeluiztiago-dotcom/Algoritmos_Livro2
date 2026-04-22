#include <stdio.h>
#include <string.h>

/*
 * Autor: Luiz Tiago Wilcke
 * Problema: encontrar a maior subsequencia comum entre duas versoes de documento.
 */

#define MAX 128

int main(void) {
    char a[] = "ALGORITMOSEREDES";
    char b[] = "ANALISEDEREDES";
    int n = (int)strlen(a);
    int m = (int)strlen(b);
    int dp[MAX][MAX] = {{0}};
    char lcs[MAX];
    int tamanho = 0;

    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            if (a[i - 1] == b[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            } else {
                dp[i][j] = dp[i - 1][j] > dp[i][j - 1] ? dp[i - 1][j] : dp[i][j - 1];
            }
        }
    }

    int i = n;
    int j = m;
    while (i > 0 && j > 0) {
        if (a[i - 1] == b[j - 1]) {
            lcs[tamanho++] = a[i - 1];
            i--;
            j--;
        } else if (dp[i - 1][j] >= dp[i][j - 1]) {
            i--;
        } else {
            j--;
        }
    }

    printf("LCS reconstruida: ");
    for (int k = tamanho - 1; k >= 0; --k) {
        putchar(lcs[k]);
    }
    printf("\nComprimento: %d\n", dp[n][m]);
    return 0;
}
