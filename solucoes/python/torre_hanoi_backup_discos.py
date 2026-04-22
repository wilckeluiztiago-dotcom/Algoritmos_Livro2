"""
Torre de Hanoi — Migração Sequencial de Discos de Backup
Autor: Luiz Tiago Wilcke

Cenário: Migração de volumes de backup entre servidores
respeitando a ordem de prioridade (Torre de Hanoi).
"""


def torre_hanoi(n, origem, destino, auxiliar, movimentos, nomes):
    if n == 1:
        movimentos.append((1, nomes[0], origem, destino))
        return
    torre_hanoi(n - 1, origem, auxiliar, destino, movimentos, nomes)
    movimentos.append((n, nomes[n - 1], origem, destino))
    torre_hanoi(n - 1, auxiliar, destino, origem, movimentos, nomes)


def main():
    volumes = [
        "Config (2GB)", "Logs (15GB)", "BD (50GB)",
        "Midia (200GB)", "Full (500GB)"
    ]
    n = len(volumes)

    print("=" * 60)
    print("  MIGRACAO DE BACKUP — Torre de Hanoi")
    print("=" * 60)
    print(f"\nVolumes: {n} | Movimentos: {2**n - 1}")
    for i, v in enumerate(volumes):
        print(f"  Disco {i+1}: {v}")

    movimentos = []
    torre_hanoi(n, "ANTIGO", "NOVO", "BUFFER", movimentos, volumes)

    print(f"\nPlano de migracao:")
    for i, (d, nome, orig, dest) in enumerate(movimentos):
        print(f"  {i+1:>2}. Mover '{nome}': {orig} -> {dest}")

    print(f"\nConcluido! {len(movimentos)} movimentos.")


if __name__ == "__main__":
    main()
