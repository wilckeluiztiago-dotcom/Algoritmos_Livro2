def busca_binaria(vetor, alvo):
    """
    Implementação da busca binária.
    """
    esquerda, direita = 0, len(vetor) - 1
    
    while esquerda <= direita:
        meio = (esquerda + direita) // 2
        
        # Verifica se o alvo está no meio
        if vetor[meio] == alvo:
            return meio
        # Se o alvo for maior, ignora a metade esquerda
        elif vetor[meio] < alvo:
            esquerda = meio + 1
        # Se o alvo for menor, ignora a metade direita
        else:
            direita = meio - 1
            
    # Se não for encontrado
    return -1

if __name__ == "__main__":
    minha_lista = [2, 3, 4, 10, 40]
    elemento_alvo = 10
    resultado = busca_binaria(minha_lista, elemento_alvo)
    
    if resultado != -1:
        print(f"Elemento encontrado no índice: {resultado}")
    else:
        print("Elemento não encontrado na lista.")
