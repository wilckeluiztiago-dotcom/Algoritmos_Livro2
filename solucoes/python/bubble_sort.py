def bubble_sort(vetor):
    """
    Bubble Sort com contagem de inversões.
    """
    total_inversoes = 0
    tamanho = len(vetor)
    for i in range(tamanho):
        for j in range(0, tamanho - i - 1):
            if vetor[j] > vetor[j + 1]:
                # Troca de elementos
                vetor[j], vetor[j + 1] = vetor[j + 1], vetor[j]
                total_inversoes += 1
    return total_inversoes

if __name__ == "__main__":
    minha_lista = [64, 34, 25, 12, 22, 11, 90]
    resultado = bubble_sort(minha_lista)
    print(f"Lista ordenada: {minha_lista}")
    print(f"Total de inversões: {resultado}")
