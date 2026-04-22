"""
GCD de Euclides — Sincronização de Processos
Autor: Luiz Tiago Wilcke

Cenário: Calcular intervalos ótimos de sincronização entre
processos com períodos diferentes usando MDC.
"""


def gcd_iterativo(a, b):
    """Algoritmo de Euclides iterativo."""
    passos = []
    while b != 0:
        passos.append((a, b, a % b))
        a, b = b, a % b
    return a, passos


def lcm(a, b):
    """Mínimo Múltiplo Comum via MDC."""
    g, _ = gcd_iterativo(a, b)
    return a * b // g


def main():
    processos = [
        ("Monitor de CPU", 6),
        ("Coleta de Métricas", 10),
        ("Backup Incremental", 15),
        ("Rotação de Logs", 12),
        ("Health Check", 8),
        ("Sincronização Cache", 9),
    ]

    print("=" * 60)
    print("  SINCRONIZAÇÃO DE PROCESSOS — GCD de Euclides")
    print("=" * 60)

    print("\nProcessos e seus ciclos (segundos):")
    for nome, ciclo in processos:
        print(f"  {nome:<25} a cada {ciclo}s")

    # Calcular GCD de todos os ciclos
    print("\nCálculo do GCD entre pares:")
    for i in range(len(processos)):
        for j in range(i + 1, len(processos)):
            n1, c1 = processos[i]
            n2, c2 = processos[j]
            g, passos = gcd_iterativo(c1, c2)
            l = lcm(c1, c2)
            print(f"  GCD({c1}, {c2}) = {g}  "
                  f"| LCM = {l}s  "
                  f"| {n1} x {n2}")

    # GCD global
    resultado = processos[0][1]
    for _, ciclo in processos[1:]:
        resultado, _ = gcd_iterativo(resultado, ciclo)

    print(f"\nGCD global: {resultado}s")
    print(f"Tick ótimo do scheduler: {resultado}s")

    # Exemplo detalhado
    a, b = 252, 105
    g, passos = gcd_iterativo(a, b)
    print(f"\nExemplo: GCD({a}, {b})")
    for aa, bb, r in passos:
        print(f"  {aa} = {aa // bb} x {bb} + {r}")
    print(f"  GCD = {g}")


if __name__ == "__main__":
    main()
