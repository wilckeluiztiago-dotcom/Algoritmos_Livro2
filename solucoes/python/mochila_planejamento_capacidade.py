"""
Autor: Luiz Tiago Wilcke
Problema: selecionar servicos para uma release limitada por horas de equipe.
"""


def mochila(itens, capacidade):
    dp = [[0] * (capacidade + 1) for _ in range(len(itens) + 1)]

    for i, (_, peso, valor) in enumerate(itens, start=1):
        for c in range(capacidade + 1):
            dp[i][c] = dp[i - 1][c]
            if peso <= c:
                dp[i][c] = max(dp[i][c], valor + dp[i - 1][c - peso])

    escolhidos = []
    c = capacidade
    for i in range(len(itens), 0, -1):
        if dp[i][c] != dp[i - 1][c]:
            nome, peso, _ = itens[i - 1]
            escolhidos.append(nome)
            c -= peso

    escolhidos.reverse()
    return dp[-1][-1], escolhidos


if __name__ == "__main__":
    itens = [
        ("Autenticacao", 2, 6),
        ("Dashboard", 5, 14),
        ("BuscaSemantica", 6, 16),
        ("Relatorios", 4, 9),
        ("MotorRecomendacao", 7, 20),
        ("Alertas", 3, 7),
    ]
    valor, escolhidos = mochila(itens, capacidade=15)
    print("Valor maximo da release:", valor)
    print("Funcionalidades escolhidas:", escolhidos)
