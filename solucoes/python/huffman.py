import heapq
from collections import Counter

def huffman_code(texto):
    """
    Problema Real: Compressão de mensagens em tempo real.
    Gerar códigos binários de tamanho variável.
    """
    frequencias = Counter(texto)
    heap = [[f, [caractere, ""]] for caractere, f in frequencias.items()]
    heapq.heapify(heap)
    
    while len(heap) > 1:
        baixo = heapq.heappop(heap)
        alto = heapq.heappop(heap)
        for par in baixo[1:]:
            par[1] = '0' + par[1]
        for par in alto[1:]:
            par[1] = '1' + par[1]
        heapq.heappush(heap, [baixo[0] + alto[0]] + baixo[1:] + alto[1:])
        
    return sorted(heapq.heappop(heap)[1:], key=lambda p: (len(p[-1]), p))

if __name__ == "__main__":
    mensagem = "exemplo de compressão huffman para logs de sistema"
    codigos = huffman_code(mensagem)
    print("Mapeamento de Bits por Caractere:")
    for char, codigo in codigos:
        print(f"'{char}': {codigo}")
