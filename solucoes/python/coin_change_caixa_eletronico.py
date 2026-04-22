"""
Coin Change — Caixa Eletrônico (Notas Mínimas)
Autor: Luiz Tiago Wilcke

Cenário: Caixa eletrônico que calcula a quantidade mínima de
cédulas para dispensar um valor solicitado pelo cliente.
"""


def coin_change(denominacoes, valor):
    """Encontra o número mínimo de cédulas/moedas para um valor.
    Retorna (min_cedulas, lista_de_cedulas) ou (-1, []) se impossível."""
    dp = [float('inf')] * (valor + 1)
    escolha = [-1] * (valor + 1)
    dp[0] = 0

    for v in range(1, valor + 1):
        for j, d in enumerate(denominacoes):
            if d <= v and dp[v - d] + 1 < dp[v]:
                dp[v] = dp[v - d] + 1
                escolha[v] = j

    if dp[valor] == float('inf'):
        return -1, []

    # Reconstruir solução
    cedulas = []
    v = valor
    while v > 0:
        cedulas.append(denominacoes[escolha[v]])
        v -= denominacoes[escolha[v]]

    return dp[valor], sorted(cedulas, reverse=True)


def main():
    # Cédulas e moedas do Real brasileiro (em centavos)
    denominacoes_centavos = [20000, 10000, 5000, 2000, 1000, 500, 200, 100, 50, 25, 10, 5]
    nomes = {
        20000: "R$200", 10000: "R$100", 5000: "R$50", 2000: "R$20",
        1000: "R$10", 500: "R$5", 200: "R$2", 100: "R$1",
        50: "R$0,50", 25: "R$0,25", 10: "R$0,10", 5: "R$0,05"
    }

    print("=" * 60)
    print("  CAIXA ELETRÔNICO — Algoritmo Coin Change (PD)")
    print("=" * 60)

    # Simular vários saques
    valores_reais = [187.50, 345.75, 89.30, 1250.00, 42.55, 500.00]

    for valor_real in valores_reais:
        valor_centavos = int(round(valor_real * 100))

        print(f"\n{'─' * 60}")
        print(f"  💳 Cliente solicita: R${valor_real:,.2f}")
        print(f"{'─' * 60}")

        qtd, cedulas = coin_change(denominacoes_centavos, valor_centavos)

        if qtd == -1:
            print(f"  ❌ Não é possível dispensar este valor.")
            continue

        print(f"  ✅ Total de cédulas/moedas: {qtd}")
        print(f"\n  📋 Composição:")

        # Agrupar por denominação
        contagem = {}
        for c in cedulas:
            contagem[c] = contagem.get(c, 0) + 1

        for denom in sorted(contagem.keys(), reverse=True):
            qtd_d = contagem[denom]
            print(f"     {qtd_d}x {nomes[denom]:<10}  = R${denom * qtd_d / 100:>10,.2f}")

        total_verificacao = sum(cedulas) / 100
        print(f"\n  🔍 Verificação: R${total_verificacao:,.2f} ✓")

    # Demonstração com denominações customizadas (moedas estrangeiras)
    print(f"\n{'=' * 60}")
    print(f"  DEMONSTRAÇÃO EXTRA: Moedas de valor ímpar")
    print(f"{'=' * 60}")

    moedas_custom = [7, 5, 3, 1]
    valor_custom = 15

    print(f"\n  Denominações: {moedas_custom}")
    print(f"  Valor alvo: {valor_custom}")

    qtd, moedas = coin_change(moedas_custom, valor_custom)
    print(f"  Mínimo de moedas: {qtd}")
    print(f"  Composição: {moedas}")

    # Caso impossível
    moedas_sem_1 = [7, 5, 3]
    valor_imp = 4

    print(f"\n  Denominações: {moedas_sem_1}")
    print(f"  Valor alvo: {valor_imp}")
    qtd2, m2 = coin_change(moedas_sem_1, valor_imp)
    if qtd2 == -1:
        print(f"  ❌ Impossível formar o valor {valor_imp} com {moedas_sem_1}")
    else:
        print(f"  Composição: {m2}")


if __name__ == "__main__":
    main()
