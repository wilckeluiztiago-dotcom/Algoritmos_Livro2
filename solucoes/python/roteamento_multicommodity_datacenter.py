"""
Autor: Luiz Tiago Wilcke
Problema: distribuir trafego de multiplos servicos em um backbone pequeno.
"""


def custo_caminho(custo, caminho):
    return sum(custo[u][v] for u, v in zip(caminho, caminho[1:]))


def rotear(capacidade, custo, commodities, candidatos):
    carga = [[0.0] * len(capacidade) for _ in capacidade]
    custo_total = 0.0
    resultado = []

    for indice, (_, _, demanda) in enumerate(commodities):
        restante = demanda
        rotas = []
        for caminho in candidatos[indice]:
            livre = min(capacidade[u][v] - carga[u][v] for u, v in zip(caminho, caminho[1:]))
            if livre <= 0 or restante <= 0:
                continue
            enviado = min(restante, livre)
            restante -= enviado
            custo_total += enviado * custo_caminho(custo, caminho)
            for u, v in zip(caminho, caminho[1:]):
                carga[u][v] += enviado
            rotas.append((caminho, enviado))
        resultado.append((indice, rotas, restante))
    return resultado, custo_total


if __name__ == "__main__":
    capacidade = [
        [0, 8, 7, 0, 0, 0],
        [0, 0, 3, 5, 0, 0],
        [0, 0, 0, 2, 6, 0],
        [0, 0, 0, 0, 0, 7],
        [0, 0, 0, 2, 0, 8],
        [0, 0, 0, 0, 0, 0],
    ]
    custo = [
        [0, 2, 3, 0, 0, 0],
        [0, 0, 1, 2, 0, 0],
        [0, 0, 0, 2, 1, 0],
        [0, 0, 0, 0, 0, 2],
        [0, 0, 0, 1, 0, 1],
        [0, 0, 0, 0, 0, 0],
    ]
    commodities = [(0, 5, 4.0), (1, 5, 3.0), (2, 5, 2.0)]
    candidatos = [
        [[0, 1, 3, 5], [0, 2, 4, 5]],
        [[1, 3, 5], [1, 2, 4, 5]],
        [[2, 4, 5], [2, 3, 5]],
    ]

    resultado, custo_total = rotear(capacidade, custo, commodities, candidatos)
    for indice, rotas, restante in resultado:
        print(f"Commodity {indice + 1}:")
        for caminho, enviado in rotas:
            print(f"  {enviado:.2f} unidades por {caminho}")
        if restante > 0:
            print(f"  Demanda residual nao atendida: {restante:.2f}")
    print(f"Custo total aproximado: {custo_total:.2f}")
