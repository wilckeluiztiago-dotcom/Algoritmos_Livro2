import heapq

def dijkstra(grafo, origem):
    """
    Problema Real: Roteamento de pacotes em uma rede de computadores.
    Encontrar o caminho com menor latência.
    """
    distancias = {no: float('inf') for no in grafo}
    distancias[origem] = 0
    fila_prioridade = [(0, origem)]

    while fila_prioridade:
        distancia_atual, no_atual = heapq.heappop(fila_prioridade)

        if distancia_atual > distancias[no_atual]:
            continue

        for vizinho, peso in grafo[no_atual].items():
            distancia = distancia_atual + peso
            if distancia < distancias[vizinho]:
                distancias[vizinho] = distancia
                heapq.heappush(fila_prioridade, (distancia, vizinho))

    return distancias

if __name__ == "__main__":
    # Grafo representando latência entre servidores (ms)
    rede = {
        'A': {'B': 4, 'H': 8},
        'B': {'A': 4, 'C': 8, 'H': 11},
        'C': {'B': 8, 'D': 7, 'F': 4, 'I': 2},
        'D': {'C': 7, 'E': 9, 'F': 14},
        'E': {'D': 9, 'F': 10},
        'F': {'C': 4, 'D': 14, 'E': 10, 'G': 2},
        'G': {'F': 2, 'H': 1, 'I': 6},
        'H': {'A': 8, 'B': 11, 'G': 1, 'I': 7},
        'I': {'C': 2, 'G': 6, 'H': 7}
    }

    resultados = dijkstra(rede, 'A')
    print("Menores latências a partir do servidor A:")
    for servidor, latencia in resultados.items():
        print(f"Para {servidor}: {latencia}ms")
