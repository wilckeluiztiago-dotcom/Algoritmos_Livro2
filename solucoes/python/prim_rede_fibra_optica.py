"""
Algoritmo de Prim — Rede de Fibra Óptica de Custo Mínimo
Autor: Luiz Tiago Wilcke

Cenário: Planejamento de rede de fibra óptica interconectando
bairros de uma cidade com custo mínimo de cabeamento.
"""

import heapq


def prim(grafo, inicio):
    """Algoritmo de Prim usando min-heap. Retorna (custo_total, arestas_agm)."""
    n = len(grafo)
    visitado = [False] * n
    custo_total = 0
    arestas_agm = []

    # (peso, destino, origem)
    heap = [(0, inicio, -1)]

    while heap and len(arestas_agm) < n:
        peso, u, pai = heapq.heappop(heap)
        if visitado[u]:
            continue
        visitado[u] = True
        custo_total += peso
        if pai != -1:
            arestas_agm.append((pai, u, peso))

        for v, w in grafo[u]:
            if not visitado[v]:
                heapq.heappush(heap, (w, v, u))

    return custo_total, arestas_agm


def main():
    # Bairros da cidade (índices)
    bairros = [
        "Centro", "Jardim América", "Vila Nova", "Santa Clara",
        "Industrial", "Boa Vista", "São José", "Parque das Flores",
        "Universitário", "Aeroporto"
    ]
    n = len(bairros)

    # Grafo: lista de adjacência (destino, custo em R$ mil)
    # Representa distâncias/custos reais de cabeamento
    grafo = [[] for _ in range(n)]

    arestas = [
        (0, 1, 120), (0, 2, 85),  (0, 4, 200),
        (1, 2, 95),  (1, 3, 150), (1, 5, 110),
        (2, 3, 70),  (2, 4, 130),
        (3, 5, 90),  (3, 6, 160),
        (4, 6, 175), (4, 7, 140),
        (5, 6, 65),  (5, 8, 105),
        (6, 7, 80),  (6, 8, 95),
        (7, 8, 110), (7, 9, 135),
        (8, 9, 75),
    ]

    for u, v, w in arestas:
        grafo[u].append((v, w))
        grafo[v].append((u, w))

    print("=" * 65)
    print("  REDE DE FIBRA ÓPTICA — Algoritmo de Prim")
    print("=" * 65)

    print(f"\n🏙️  Bairros ({n}):")
    for i, nome in enumerate(bairros):
        print(f"  [{i}] {nome}")

    print(f"\n🔗 Conexões possíveis ({len(arestas)}):")
    for u, v, w in arestas:
        print(f"  {bairros[u]:<20} ↔ {bairros[v]:<20} R${w}k")

    custo, agm = prim(grafo, 0)

    print("\n" + "=" * 65)
    print("  RESULTADO — Árvore Geradora Mínima")
    print("=" * 65)

    print(f"\n🌐 Cabos de fibra a instalar ({len(agm)} conexões):")
    for u, v, w in agm:
        print(f"  🔌 {bairros[u]:<20} ↔ {bairros[v]:<20} R${w}k")

    print(f"\n💰 Custo total da rede: R${custo}k (R${custo * 1000:,.2f})")
    print(f"📊 Economia vs todas as conexões: R${sum(w for _,_,w in arestas) - custo}k")


if __name__ == "__main__":
    main()
