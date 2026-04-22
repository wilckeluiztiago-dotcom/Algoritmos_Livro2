"""
ShellSort — Ordenação de Inventário de Produtos
Autor: Luiz Tiago Wilcke

Cenário: Sistema de controle de estoque que ordena produtos
por código SKU para otimizar a localização em armazém.
"""

def shellsort(arr, key=lambda x: x):
    """Ordena uma lista usando ShellSort com gaps de Knuth."""
    n = len(arr)
    # Sequência de gaps de Knuth: 1, 4, 13, 40, 121, ...
    gap = 1
    while gap < n // 3:
        gap = gap * 3 + 1

    while gap > 0:
        for i in range(gap, n):
            temp = arr[i]
            j = i
            while j >= gap and key(arr[j - gap]) > key(temp):
                arr[j] = arr[j - gap]
                j -= gap
            arr[j] = temp
        gap //= 3
    return arr


def main():
    # Inventário de produtos: (SKU, nome, quantidade, preço)
    inventario = [
        (4521, "Parafuso M6x20", 15000, 0.12),
        (1203, "Porca Sextavada M8", 8500, 0.18),
        (7845, "Arruela Lisa 1/4", 22000, 0.05),
        (3312, "Rebite Pop 4mm", 30000, 0.08),
        (9901, "Chapa Aço 2mm", 120, 45.90),
        (2204, "Barra Roscada M10", 340, 12.50),
        (5567, "Abraçadeira Nylon", 5000, 0.15),
        (6678, "Espaçador Plástico", 7800, 0.22),
        (1100, "Fita Isolante 19mm", 900, 3.40),
        (8832, "Conector RJ45", 4500, 1.20),
        (4400, "Fusível 10A", 2000, 0.95),
        (3300, "Terminal Olhal", 6000, 0.30),
    ]

    print("=" * 70)
    print("  SISTEMA DE ORDENAÇÃO DE INVENTÁRIO — ShellSort")
    print("=" * 70)

    print("\n📦 Inventário original:")
    print(f"  {'SKU':<8} {'Produto':<25} {'Qtd':<8} {'Preço':>8}")
    print("  " + "-" * 52)
    for sku, nome, qtd, preco in inventario:
        print(f"  {sku:<8} {nome:<25} {qtd:<8} R${preco:>6.2f}")

    # Ordenar por SKU
    shellsort(inventario, key=lambda x: x[0])

    print("\n✅ Inventário ordenado por SKU (ShellSort, gaps de Knuth):")
    print(f"  {'SKU':<8} {'Produto':<25} {'Qtd':<8} {'Preço':>8}")
    print("  " + "-" * 52)
    for sku, nome, qtd, preco in inventario:
        print(f"  {sku:<8} {nome:<25} {qtd:<8} R${preco:>6.2f}")

    # Ordenar por preço (decrescente)
    shellsort(inventario, key=lambda x: -x[3])

    print("\n💰 Inventário ordenado por preço (maior → menor):")
    print(f"  {'SKU':<8} {'Produto':<25} {'Qtd':<8} {'Preço':>8}")
    print("  " + "-" * 52)
    for sku, nome, qtd, preco in inventario:
        print(f"  {sku:<8} {nome:<25} {qtd:<8} R${preco:>6.2f}")

    total_itens = sum(item[2] for item in inventario)
    valor_total = sum(item[2] * item[3] for item in inventario)
    print(f"\n📊 Total de itens: {total_itens:,}")
    print(f"📊 Valor total do estoque: R${valor_total:,.2f}")


if __name__ == "__main__":
    main()
