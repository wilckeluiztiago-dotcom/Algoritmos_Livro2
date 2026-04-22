"""
Autor: Luiz Tiago Wilcke
Problema: calcular todas as menores rotas entre terminais urbanos.
"""


def floyd_warshall(dist):
    n = len(dist)
    for k in range(n):
        for i in range(n):
            for j in range(n):
                if dist[i][k] + dist[k][j] < dist[i][j]:
                    dist[i][j] = dist[i][k] + dist[k][j]
    return dist


if __name__ == "__main__":
    inf = 10**6
    matriz = [
        [0, 3, inf, 7, inf],
        [8, 0, 2, inf, inf],
        [5, inf, 0, 1, 4],
        [2, inf, inf, 0, 3],
        [inf, inf, inf, inf, 0],
    ]
    for linha in floyd_warshall(matriz):
        print(linha)
