#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * Autor: Luiz Tiago Wilcke
 * Problema: indexar uma sequencia genomica para consultas de padrao.
 */

static const char *texto_global;

static int comparar_sufixos(const void *a, const void *b) {
    int i = *(const int *)a;
    int j = *(const int *)b;
    return strcmp(texto_global + i, texto_global + j);
}

int main(void) {
    char texto[] = "GATAGACA$";
    int n = (int)strlen(texto);
    int sa[32];

    texto_global = texto;
    for (int i = 0; i < n; ++i) {
        sa[i] = i;
    }
    qsort(sa, (size_t)n, sizeof(int), comparar_sufixos);

    printf("Suffix array da sequencia:\n");
    for (int i = 0; i < n; ++i) {
        printf("%2d -> %s\n", sa[i], texto + sa[i]);
    }
    return 0;
}
