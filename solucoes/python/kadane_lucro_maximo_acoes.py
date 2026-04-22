"""
Algoritmo de Kadane — Lucro Máximo em Ações
Autor: Luiz Tiago Wilcke

Cenário: Análise de variações diárias de preço de ações para
encontrar o período contínuo de maior ganho acumulado.
"""


def kadane(variacao):
    """Encontra o subarray de soma máxima (Kadane).
    Retorna (soma_maxima, inicio, fim)."""
    n = len(variacao)
    max_atual = variacao[0]
    max_global = variacao[0]
    inicio = fim = temp_inicio = 0

    for i in range(1, n):
        if variacao[i] > max_atual + variacao[i]:
            max_atual = variacao[i]
            temp_inicio = i
        else:
            max_atual += variacao[i]

        if max_atual > max_global:
            max_global = max_atual
            inicio = temp_inicio
            fim = i

    return max_global, inicio, fim


def main():
    # Dados simulados: variação diária de preço (R$/ação)
    acoes = {
        "PETR4": {
            "nome": "Petrobras PN",
            "variacoes": [1.20, -0.50, 2.30, -1.10, 0.80, 3.50,
                          -0.20, 1.80, -4.50, 2.10, 0.90, -0.30,
                          1.50, 2.20, -0.80, 0.60, -3.20, 1.40,
                          0.50, -0.10],
            "preco_base": 28.50,
        },
        "VALE3": {
            "nome": "Vale ON",
            "variacoes": [-2.10, 1.50, -0.30, 3.80, 2.10, -1.50,
                          0.70, -0.40, -2.80, 1.20, 4.50, 1.30,
                          -0.90, 2.80, -6.50, 0.80, 1.10, -0.60,
                          3.20, 0.90],
            "preco_base": 62.30,
        },
        "ITUB4": {
            "nome": "Itaú Unibanco PN",
            "variacoes": [0.30, 0.50, -0.20, 0.80, 1.10, 0.40,
                          -0.60, 0.20, 0.90, -0.10, 0.30, 0.70,
                          -1.50, -0.80, 0.10, 0.40, 0.60, 0.30,
                          -0.20, 0.50],
            "preco_base": 33.80,
        },
    }

    dias_semana = ["Seg", "Ter", "Qua", "Qui", "Sex"]

    print("=" * 70)
    print("  ANÁLISE DE LUCRO MÁXIMO EM AÇÕES — Algoritmo de Kadane")
    print("=" * 70)

    for ticker, dados in acoes.items():
        print(f"\n{'─' * 70}")
        print(f"📈 {ticker} — {dados['nome']}")
        print(f"   Preço base: R${dados['preco_base']:.2f}")
        print(f"{'─' * 70}")

        variacoes = dados["variacoes"]
        n = len(variacoes)

        print(f"\n  Variações diárias (R$/ação) — {n} pregões ({n//5} semanas):")
        for semana in range(n // 5):
            inicio_s = semana * 5
            linha = f"  Sem {semana+1}: "
            for d in range(5):
                idx = inicio_s + d
                v = variacoes[idx]
                sinal = "+" if v >= 0 else ""
                icone = "🟢" if v >= 0 else "🔴"
                linha += f"{icone}{dias_semana[d]}:{sinal}{v:.2f}  "
            print(linha)

        lucro_max, ini, fim = kadane(variacoes)

        sem_ini = ini // 5 + 1
        dia_ini = dias_semana[ini % 5]
        sem_fim = fim // 5 + 1
        dia_fim = dias_semana[fim % 5]

        print(f"\n  🏆 MELHOR PERÍODO CONTÍNUO:")
        print(f"     Início: Semana {sem_ini}, {dia_ini} (dia {ini+1})")
        print(f"     Fim:    Semana {sem_fim}, {dia_fim} (dia {fim+1})")
        print(f"     Duração: {fim - ini + 1} pregões")
        print(f"     Ganho acumulado: R${lucro_max:+.2f}/ação")

        # Calcular retorno percentual
        retorno_pct = (lucro_max / dados["preco_base"]) * 100
        print(f"     Retorno: {retorno_pct:+.2f}%")

        # Se investisse R$10000
        qtd_acoes = int(10000 / dados["preco_base"])
        lucro_total = qtd_acoes * lucro_max
        print(f"\n  💰 Simulação com investimento de R$10.000:")
        print(f"     Ações compradas: {qtd_acoes}")
        print(f"     Lucro no período: R${lucro_total:,.2f}")


if __name__ == "__main__":
    main()
