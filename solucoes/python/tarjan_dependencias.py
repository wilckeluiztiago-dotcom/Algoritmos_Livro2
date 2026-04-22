"""
Autor: Luiz Tiago Wilcke
Problema: detectar componentes fortemente conexas em modulos de um sistema.
"""


def tarjan(grafo):
    indice = 0
    pilha = []
    em_pilha = set()
    ids = {}
    low = {}
    componentes = []

    def strong_connect(u):
        nonlocal indice
        ids[u] = indice
        low[u] = indice
        indice += 1
        pilha.append(u)
        em_pilha.add(u)

        for v in grafo[u]:
            if v not in ids:
                strong_connect(v)
                low[u] = min(low[u], low[v])
            elif v in em_pilha:
                low[u] = min(low[u], ids[v])

        if low[u] == ids[u]:
            componente = []
            while True:
                v = pilha.pop()
                em_pilha.remove(v)
                componente.append(v)
                if v == u:
                    break
            componentes.append(componente)

    for vertice in grafo:
        if vertice not in ids:
            strong_connect(vertice)

    return componentes


if __name__ == "__main__":
    grafo = {
        "Auth": ["Billing"],
        "Billing": ["Catalogo"],
        "Catalogo": ["Auth", "Busca"],
        "Busca": ["Cache"],
        "Cache": ["Busca", "Gateway"],
        "Gateway": ["Notificacao"],
        "Notificacao": ["Relatorios"],
        "Relatorios": [],
    }

    for componente in tarjan(grafo):
        print("Componente fortemente conexa:", componente)
