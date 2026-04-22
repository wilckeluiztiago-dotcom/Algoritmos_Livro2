#include <stdio.h>
#include <string.h>

/*
 * Autor: Luiz Tiago Wilcke
 * Problema: localizar padrao sensivel em um trecho extenso de codigo.
 */

#define BASE 256
#define MOD 101

int main(void) {
    char texto[] = "token=abc123;user=admin;token=abc123;scope=write";
    char padrao[] = "token=abc123";
    int n = (int)strlen(texto);
    int m = (int)strlen(padrao);
    int h = 1;
    int hp = 0;
    int ht = 0;

    for (int i = 0; i < m - 1; ++i) {
        h = (h * BASE) % MOD;
    }
    for (int i = 0; i < m; ++i) {
        hp = (BASE * hp + padrao[i]) % MOD;
        ht = (BASE * ht + texto[i]) % MOD;
    }

    for (int s = 0; s <= n - m; ++s) {
        if (hp == ht && strncmp(texto + s, padrao, (size_t)m) == 0) {
            printf("Padrao encontrado no deslocamento %d\n", s);
        }
        if (s < n - m) {
            ht = (BASE * (ht - texto[s] * h) + texto[s + m]) % MOD;
            if (ht < 0) {
                ht += MOD;
            }
        }
    }
    return 0;
}
