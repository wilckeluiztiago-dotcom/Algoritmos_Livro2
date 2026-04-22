#include <stdio.h>
#include <string.h>

/*
 * Autor: Luiz Tiago Wilcke
 * Problema: localizar uma assinatura de intrusao em logs de rede.
 */

static void construir_lps(const char *padrao, int lps[]) {
    int comprimento = 0;
    int i = 1;
    lps[0] = 0;

    while (padrao[i] != '\0') {
        if (padrao[i] == padrao[comprimento]) {
            comprimento++;
            lps[i] = comprimento;
            i++;
        } else if (comprimento != 0) {
            comprimento = lps[comprimento - 1];
        } else {
            lps[i] = 0;
            i++;
        }
    }
}

static void kmp(const char *texto, const char *padrao) {
    int n = (int)strlen(texto);
    int m = (int)strlen(padrao);
    int lps[128];
    int i = 0;
    int j = 0;

    construir_lps(padrao, lps);

    while (i < n) {
        if (padrao[j] == texto[i]) {
            i++;
            j++;
        }

        if (j == m) {
            printf("Assinatura encontrada na posicao %d\n", i - j);
            j = lps[j - 1];
        } else if (i < n && padrao[j] != texto[i]) {
            if (j != 0) {
                j = lps[j - 1];
            } else {
                i++;
            }
        }
    }
}

int main(void) {
    const char *log =
        "GET /index|OK|POST /login|OK|DROP TABLE users|ALERTA|PATCH /config";
    const char *assinatura = "DROP TABLE";

    printf("Varredura de assinatura maliciosa com KMP:\n");
    kmp(log, assinatura);
    return 0;
}
