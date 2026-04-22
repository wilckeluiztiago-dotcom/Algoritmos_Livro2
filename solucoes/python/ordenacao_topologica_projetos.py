"""
Autor: Luiz Tiago Wilcke
Problema: ordenar etapas de um projeto de software com dependencias.
"""

from collections import deque


def ordenacao_topologica(grafo):
    graus = {vertice: 0 for vertice in grafo}
    for u in grafo:
        for v in grafo[u]:
            graus[v] += 1

    fila = deque([v for v, grau in graus.items() if grau == 0])
    ordem = []

    while fila:
        u = fila.popleft()
        ordem.append(u)
        for v in grafo[u]:
            graus[v] -= 1
            if graus[v] == 0:
                fila.append(v)

    if len(ordem) != len(grafo):
        raise ValueError("O grafo de tarefas possui ciclo.")
    return ordem


if __name__ == "__main__":
    grafo = {
        "ColetaRequisitos": ["ModelagemDados", "API"],
        "ModelagemDados": ["Frontend"],
        "API": ["TestesUnitarios"],
        "Frontend": ["Integracao"],
        "TestesUnitarios": ["Integracao"],
        "Integracao": ["Deploy"],
        "Deploy": ["Monitoramento"],
        "Monitoramento": [],
    }

    print("Sequencia viavel do projeto:")
    for indice, tarefa in enumerate(ordenacao_topologica(grafo), start=1):
        print(f"{indice}. {tarefa}")
