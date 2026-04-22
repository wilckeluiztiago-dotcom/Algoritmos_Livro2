"""
Autor: Luiz Tiago Wilcke
Problema: delimitar a area externa de sensores espalhados em campo.
"""


def orientacao(a, b, c):
    valor = (b[1] - a[1]) * (c[0] - b[0]) - (b[0] - a[0]) * (c[1] - b[1])
    if valor == 0:
        return 0
    return 1 if valor > 0 else 2


def graham_scan(pontos):
    pivor = min(pontos, key=lambda p: (p[1], p[0]))
    ordenados = sorted(
        (p for p in pontos if p != pivor),
        key=lambda p: (
            0 if p == pivor else __import__("math").atan2(p[1] - pivor[1], p[0] - pivor[0]),
            (p[0] - pivor[0]) ** 2 + (p[1] - pivor[1]) ** 2,
        ),
    )
    pilha = [pivor, ordenados[0], ordenados[1]]
    for ponto in ordenados[2:]:
        while len(pilha) >= 2 and orientacao(pilha[-2], pilha[-1], ponto) != 2:
            pilha.pop()
        pilha.append(ponto)
    return pilha


if __name__ == "__main__":
    pontos = [(0, 3), (2, 2), (1, 1), (2, 1), (3, 0), (0, 0), (3, 3)]
    print("Fecho convexo:", graham_scan(pontos))
