"""
Autor: Luiz Tiago Wilcke
Problema: indexar uma sequencia genomica para consultas de padrao.
"""


def suffix_array(texto):
    return sorted(range(len(texto)), key=lambda i: texto[i:])


if __name__ == "__main__":
    texto = "GATAGACA$"
    sa = suffix_array(texto)
    print("Suffix array da sequencia:")
    for indice in sa:
        print(f"{indice:2d} -> {texto[indice:]}")
