"""
Autor: Luiz Tiago Wilcke
Problema: combinar matrizes de risco e retorno em uma carteira compacta.
"""


def strassen_2x2(a, b):
    p1 = (a[0][0] + a[1][1]) * (b[0][0] + b[1][1])
    p2 = (a[1][0] + a[1][1]) * b[0][0]
    p3 = a[0][0] * (b[0][1] - b[1][1])
    p4 = a[1][1] * (b[1][0] - b[0][0])
    p5 = (a[0][0] + a[0][1]) * b[1][1]
    p6 = (a[1][0] - a[0][0]) * (b[0][0] + b[0][1])
    p7 = (a[0][1] - a[1][1]) * (b[1][0] + b[1][1])
    return [
        [p1 + p4 - p5 + p7, p3 + p5],
        [p2 + p4, p1 - p2 + p3 + p6],
    ]


if __name__ == "__main__":
    risco = [[4, 2], [1, 3]]
    exposicao = [[5, 1], [2, 6]]
    resultado = strassen_2x2(risco, exposicao)
    print("Matriz combinada de risco x exposicao:")
    for linha in resultado:
        print(linha)
