"""
Autor: Luiz Tiago Wilcke
Problema: encontrar o menor custo de distribuicao entre centros logisticos
mesmo com trechos promocionais de custo negativo.
"""


def bellman_ford(arestas, total_vertices, origem):
    distancias = [10**9] * total_vertices
    predecessores = [-1] * total_vertices
    distancias[origem] = 0

    for _ in range(total_vertices - 1):
        alterou = False
        for u, v, peso in arestas:
            if distancias[u] + peso < distancias[v]:
                distancias[v] = distancias[u] + peso
                predecessores[v] = u
                alterou = True
        if not alterou:
            break

    for u, v, peso in arestas:
        if distancias[u] + peso < distancias[v]:
            raise ValueError("Ha ciclo negativo no planejamento logistico.")

    return distancias, predecessores


def reconstruir(predecessores, destino):
    caminho = []
    while destino != -1:
        caminho.append(destino)
        destino = predecessores[destino]
    return list(reversed(caminho))


if __name__ == "__main__":
    arestas = [
        (0, 1, 7),
        (0, 2, 9),
        (1, 3, 3),
        (1, 4, -2),
        (2, 1, 2),
        (2, 4, 4),
        (3, 5, 2),
        (4, 3, 5),
        (4, 5, 6),
    ]

    distancias, predecessores = bellman_ford(arestas, total_vertices=6, origem=0)
    print("Menores custos a partir do centro 0:")
    for destino, custo in enumerate(distancias):
        print(f"Destino {destino} | custo = {custo} | rota = {reconstruir(predecessores, destino)}")
