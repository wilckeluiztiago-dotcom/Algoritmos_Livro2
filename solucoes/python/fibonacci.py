def fibonacci(n):
    """
    Cálculo de Fibonacci usando Programação Dinâmica.
    Otimização de tempo para O(n).
    """
    if n <= 1:
        return n
    
    tabela = [0] * (n + 1)
    tabela[1] = 1
    
    for i in range(2, n + 1):
        tabela[i] = tabela[i - 1] + tabela[i - 2]
        
    return tabela[n]

if __name__ == "__main__":
    numero = 50
    resultado = fibonacci(numero)
    print(f"O Fibonacci de {numero} é {resultado}")
