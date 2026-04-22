#include <stdio.h>

/**
 * Cálculo de Fibonacci usando Programação Dinâmica (Memoização)
 * para otimizar o tempo de execução de O(2^n) para O(n).
 */
long long fibonacci(int n) {
    long long tabela[n + 1];
    tabela[0] = 0;
    if (n > 0) tabela[1] = 1;
    
    for (int i = 2; i <= n; i++) {
        tabela[i] = tabela[i - 1] + tabela[i - 2];
    }
    
    return tabela[n];
}

int main() {
    int numero = 50;
    printf("Fibonacci de %d é %lld\n", numero, fibonacci(numero));
    return 0;
}
