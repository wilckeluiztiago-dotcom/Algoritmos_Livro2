"""
Autor: Luiz Tiago Wilcke
Problema: maximizar a distribuicao de agua entre reservatorios.
"""


def push_relabel(capacidade, origem, destino):
    n = len(capacidade)
    fluxo = [[0] * n for _ in range(n)]
    excesso = [0] * n
    altura = [0] * n
    altura[origem] = n

    def push(u, v):
        residual = capacidade[u][v] - fluxo[u][v]
        envio = min(excesso[u], residual)
        fluxo[u][v] += envio
        fluxo[v][u] -= envio
        excesso[u] -= envio
        excesso[v] += envio

    def relabel(u):
        candidatos = [
            altura[v]
            for v in range(n)
            if capacidade[u][v] - fluxo[u][v] > 0
        ]
        if candidatos:
            altura[u] = min(candidatos) + 1

    for v in range(n):
        if capacidade[origem][v] > 0:
            fluxo[origem][v] = capacidade[origem][v]
            fluxo[v][origem] = -capacidade[origem][v]
            excesso[v] = capacidade[origem][v]
            excesso[origem] -= capacidade[origem][v]

    while True:
        ativos = [u for u in range(n) if u not in (origem, destino) and excesso[u] > 0]
        if not ativos:
            break
        u = ativos[0]
        enviou = False
        for v in range(n):
            if capacidade[u][v] - fluxo[u][v] > 0 and altura[u] == altura[v] + 1:
                push(u, v)
                enviou = True
                if excesso[u] == 0:
                    break
        if not enviou:
            relabel(u)

    return excesso[destino]


if __name__ == "__main__":
    capacidade = [
        [0, 16, 13, 0, 0, 0],
        [0, 0, 10, 12, 0, 0],
        [0, 4, 0, 0, 14, 0],
        [0, 0, 9, 0, 0, 20],
        [0, 0, 0, 7, 0, 4],
        [0, 0, 0, 0, 0, 0],
    ]
    print("Fluxo maximo de agua transportado:", push_relabel(capacidade, 0, 5))
