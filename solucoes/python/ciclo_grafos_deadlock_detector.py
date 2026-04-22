"""
Detecção de Ciclos em Grafos — Detector de Deadlock
Autor: Luiz Tiago Wilcke

Cenário: Sistema operacional que usa DFS para detectar deadlocks
em um grafo de espera de processos (wait-for graph).
"""


def detectar_ciclo_dirigido(grafo, n):
    """Detecta ciclos em grafo dirigido usando DFS com coloração.
    Retorna (tem_ciclo, ciclo) onde ciclo é a lista de nós no ciclo."""
    BRANCO, CINZA, PRETO = 0, 1, 2
    cor = [BRANCO] * n
    pai = [-1] * n
    ciclo_encontrado = []

    def dfs(u):
        cor[u] = CINZA
        for v in grafo[u]:
            if cor[v] == CINZA:
                # Aresta de retorno: ciclo encontrado
                # Reconstruir o ciclo
                ciclo = [v, u]
                atual = u
                while atual != v:
                    atual = pai[atual]
                    if atual == -1:
                        break
                    ciclo.append(atual)
                ciclo.reverse()
                ciclo_encontrado.extend(ciclo)
                return True
            if cor[v] == BRANCO:
                pai[v] = u
                if dfs(v):
                    return True
        cor[u] = PRETO
        return False

    for u in range(n):
        if cor[u] == BRANCO:
            if dfs(u):
                return True, ciclo_encontrado

    return False, []


def main():
    processos = [
        "PID 1001 (apache2)",
        "PID 1002 (mysql)",
        "PID 1003 (python3)",
        "PID 1004 (node)",
        "PID 1005 (postgres)",
        "PID 1006 (redis)",
        "PID 1007 (nginx)",
        "PID 1008 (java)",
    ]
    n = len(processos)

    print("=" * 65)
    print("  DETECTOR DE DEADLOCK — Detecção de Ciclos em Grafos")
    print("=" * 65)

    # ---- Cenário 1: COM deadlock ----
    print("\n📋 Cenário 1: Sistema com deadlock")
    print("  (processo → espera pelo recurso bloqueado por outro processo)")

    # Grafo de espera (wait-for graph)
    grafo1 = [[] for _ in range(n)]
    esperas = [
        (0, 1, "mutex_db"),       # apache espera mysql
        (1, 2, "file_lock"),      # mysql espera python
        (2, 3, "socket_8080"),    # python espera node
        (3, 0, "shared_mem"),     # node espera apache → CICLO!
        (4, 5, "cache_lock"),     # postgres espera redis
        (6, 7, "pipe_stdout"),    # nginx espera java
    ]

    for u, v, recurso in esperas:
        grafo1[u].append(v)
        print(f"  🔒 {processos[u]:<25} espera recurso '{recurso}' "
              f"bloqueado por {processos[v]}")

    tem_ciclo, ciclo = detectar_ciclo_dirigido(grafo1, n)

    if tem_ciclo:
        print(f"\n  ⚠️  DEADLOCK DETECTADO!")
        print(f"  Ciclo de dependência:")
        for i, pid in enumerate(ciclo):
            seta = " → " if i < len(ciclo) - 1 else " → (volta)"
            print(f"    {processos[pid]}{seta}")
        print(f"\n  🔧 Recomendação: Finalizar {processos[ciclo[0]]} para quebrar o ciclo")
    else:
        print("\n  ✅ Nenhum deadlock detectado.")

    # ---- Cenário 2: SEM deadlock ----
    print("\n" + "-" * 65)
    print("\n📋 Cenário 2: Sistema sem deadlock")

    grafo2 = [[] for _ in range(n)]
    esperas2 = [
        (0, 1, "mutex_db"),
        (1, 2, "file_lock"),
        (2, 4, "socket_5432"),
        (3, 5, "cache_lock"),
        (6, 7, "pipe_stdout"),
    ]

    for u, v, recurso in esperas2:
        grafo2[u].append(v)
        print(f"  🔒 {processos[u]:<25} espera {processos[v]}")

    tem_ciclo2, ciclo2 = detectar_ciclo_dirigido(grafo2, n)

    if tem_ciclo2:
        print(f"\n  ⚠️  DEADLOCK DETECTADO!")
    else:
        print(f"\n  ✅ Nenhum deadlock detectado. Sistema seguro.")

    # ---- Cenário 3: Múltiplos ciclos ----
    print("\n" + "-" * 65)
    print("\n📋 Cenário 3: Sistema com ciclo complexo")

    grafo3 = [[] for _ in range(n)]
    esperas3 = [
        (4, 5, "semaforo_A"),
        (5, 6, "semaforo_B"),
        (6, 4, "semaforo_C"),  # CICLO: 4→5→6→4
    ]

    for u, v, recurso in esperas3:
        grafo3[u].append(v)
        print(f"  🔒 {processos[u]:<25} espera {processos[v]}")

    tem_ciclo3, ciclo3 = detectar_ciclo_dirigido(grafo3, n)
    if tem_ciclo3:
        print(f"\n  ⚠️  DEADLOCK DETECTADO!")
        nomes = [processos[p] for p in ciclo3]
        print(f"  Processos envolvidos: {' → '.join(nomes)}")


if __name__ == "__main__":
    main()
