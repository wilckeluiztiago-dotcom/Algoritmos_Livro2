/*
 * Torre de Hanoi — Migracao de Discos de Backup
 * Autor: Luiz Tiago Wilcke
 * Cenario: Migracao de volumes entre servidores (Torre de Hanoi).
 */
#include <stdio.h>

const char *volumes[] = {
    "Config (2GB)", "Logs (15GB)", "BD (50GB)",
    "Midia (200GB)", "Full (500GB)"
};
int total_mov = 0;

void hanoi(int n, const char *orig, const char *dest, const char *aux) {
    if (n == 1) {
        total_mov++;
        printf("  %2d. Mover '%s': %s -> %s\n",
               total_mov, volumes[0], orig, dest);
        return;
    }
    hanoi(n - 1, orig, aux, dest);
    total_mov++;
    printf("  %2d. Mover '%s': %s -> %s\n",
           total_mov, volumes[n - 1], orig, dest);
    hanoi(n - 1, aux, dest, orig);
}

int main(void) {
    int n = 5;
    printf("=== MIGRACAO DE BACKUP — Torre de Hanoi ===\n\n");

    printf("Volumes (%d):\n", n);
    for (int i = 0; i < n; i++)
        printf("  Disco %d: %s\n", i + 1, volumes[i]);

    printf("\nMovimentos necessarios: %d\n\n", (1 << n) - 1);
    printf("Plano de migracao:\n");

    hanoi(n, "SRV-ANTIGO", "SRV-NOVO", "SRV-BUFFER");

    printf("\nConcluido! %d movimentos.\n", total_mov);
    return 0;
}
