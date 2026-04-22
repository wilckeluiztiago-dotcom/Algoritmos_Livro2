"""
Algoritmo de Kruskal — Rede Elétrica Interconectando Cidades
Autor: Luiz Tiago Wilcke

Cenário: Planejamento de linhas de transmissão elétrica entre
cidades de uma região usando custo mínimo (árvore geradora mínima).
"""


class UnionFind:
    def __init__(self, n):
        self.pai = list(range(n))
        self.rank = [0] * n

    def find(self, x):
        if self.pai[x] != x:
            self.pai[x] = self.find(self.pai[x])  # Compressão de caminho
        return self.pai[x]

    def union(self, x, y):
        rx, ry = self.find(x), self.find(y)
        if rx == ry:
            return False
        # União por rank
        if self.rank[rx] < self.rank[ry]:
            rx, ry = ry, rx
        self.pai[ry] = rx
        if self.rank[rx] == self.rank[ry]:
            self.rank[rx] += 1
        return True


def kruskal(n, arestas):
    """Algoritmo de Kruskal. Retorna (custo_total, arestas_agm)."""
    arestas_ordenadas = sorted(arestas, key=lambda x: x[2])
    uf = UnionFind(n)
    agm = []
    custo_total = 0

    for u, v, w in arestas_ordenadas:
        if uf.union(u, v):
            agm.append((u, v, w))
            custo_total += w
            if len(agm) == n - 1:
                break

    return custo_total, agm


def main():
    cidades = [
        "Joinville", "Florianópolis", "Blumenau", "Chapecó",
        "Criciúma", "Lages", "Jaraguá do Sul", "Itajaí",
        "Tubarão", "Balneário Camboriú"
    ]
    n = len(cidades)

    # Arestas: (cidade_a, cidade_b, custo_milhoes)
    arestas = [
        (0, 1, 180), (0, 2, 95),   (0, 6, 40),
        (0, 7, 110), (1, 4, 195),  (1, 7, 85),
        (1, 9, 70),  (2, 3, 310),  (2, 5, 220),
        (2, 6, 55),  (2, 7, 65),   (3, 5, 175),
        (4, 5, 250), (4, 8, 60),   (5, 3, 175),
        (5, 8, 140), (6, 7, 75),   (7, 9, 25),
        (8, 4, 60),  (8, 1, 210),  (9, 1, 70),
    ]

    print("=" * 70)
    print("  REDE ELÉTRICA REGIONAL — Algoritmo de Kruskal")
    print("=" * 70)

    print(f"\n🏙️  Cidades ({n}):")
    for i, nome in enumerate(cidades):
        print(f"  [{i}] {nome}")

    custo_todas = sum(w for _, _, w in arestas)
    print(f"\n🔗 Linhas de transmissão possíveis: {len(arestas)}")
    print(f"💰 Custo total se todas fossem construídas: R${custo_todas}M")

    custo, agm = kruskal(n, arestas)

    print("\n" + "=" * 70)
    print("  RESULTADO — Rede de Custo Mínimo (Kruskal)")
    print("=" * 70)

    print(f"\n⚡ Linhas de transmissão selecionadas ({len(agm)}):")
    for u, v, w in agm:
        print(f"  ⚡ {cidades[u]:<22} ↔ {cidades[v]:<22} R${w}M")

    print(f"\n💰 Custo total da rede: R${custo}M")
    economia = custo_todas - custo
    print(f"📊 Economia: R${economia}M ({economia/custo_todas*100:.1f}%)")
    print(f"📊 Conexões: {len(agm)} de {len(arestas)} possíveis")


if __name__ == "__main__":
    main()
