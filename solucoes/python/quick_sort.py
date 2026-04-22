def quick_sort(vetor):
    """
    Implementação do algoritmo QuickSort.
    """
    if len(vetor) <= 1:
        return vetor
    else:
        pivo = vetor[0]
        menores = [item for item in vetor[1:] if item <= pivo]
        maiores = [item for item in vetor[1:] if item > pivo]
        return quick_sort(menores) + [pivo] + quick_sort(maiores)

if __name__ == "__main__":
    minha_lista = [10, 7, 8, 9, 1, 5]
    lista_ordenada = quick_sort(minha_lista)
    print(f"Lista ordenada: {lista_ordenada}")
