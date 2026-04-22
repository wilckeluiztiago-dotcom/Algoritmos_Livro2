import numpy as np

def aplicar_filtro(imagem, filtro):
    """
    Problema Real: Aplicação de filtro de detecção de bordas em imagem.
    Usa multiplicação de matrizes (convolução).
    """
    return np.dot(imagem, filtro)

if __name__ == "__main__":
    # Representação simplificada de um bloco de pixels 3x3
    bloco_imagem = np.array([
        [10, 20, 10],
        [20, 80, 20],
        [10, 20, 10]
    ])
    
    # Filtro de nitidez (Kernel)
    filtro_nitidez = np.array([
        [0, -1, 0],
        [-1, 5, -1],
        [0, -1, 0]
    ])
    
    resultado = aplicar_filtro(bloco_imagem, filtro_nitidez)
    print("Bloco de pixels após filtragem:")
    print(resultado)
