#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

/*
 * Autor: Luiz Tiago Wilcke
 * Problema: testar primalidade para geracao de chaves.
 */

static uint64_t mod_pow(uint64_t base, uint64_t exp, uint64_t mod) {
    uint64_t resultado = 1;
    while (exp > 0) {
        if (exp & 1ULL) {
            resultado = (resultado * base) % mod;
        }
        base = (base * base) % mod;
        exp >>= 1ULL;
    }
    return resultado;
}

static bool miller_rabin(uint64_t n) {
    if (n < 4) {
        return n == 2 || n == 3;
    }
    if ((n & 1ULL) == 0) {
        return false;
    }

    uint64_t d = n - 1;
    int s = 0;
    while ((d & 1ULL) == 0) {
        d >>= 1ULL;
        s++;
    }

    uint64_t bases[] = {2, 3, 5, 7, 11};
    for (int i = 0; i < 5; ++i) {
        uint64_t a = bases[i];
        if (a >= n) {
            continue;
        }
        uint64_t x = mod_pow(a, d, n);
        if (x == 1 || x == n - 1) {
            continue;
        }
        bool passou = false;
        for (int r = 1; r < s; ++r) {
            x = (x * x) % n;
            if (x == n - 1) {
                passou = true;
                break;
            }
        }
        if (!passou) {
            return false;
        }
    }
    return true;
}

int main(void) {
    uint64_t candidatos[] = {101, 1009, 65537, 99991, 104729};
    for (int i = 0; i < 5; ++i) {
        printf("%llu -> %s\n",
               (unsigned long long)candidatos[i],
               miller_rabin(candidatos[i]) ? "provavelmente primo" : "composto");
    }
    return 0;
}
