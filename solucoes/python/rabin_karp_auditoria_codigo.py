"""
Autor: Luiz Tiago Wilcke
Problema: localizar padrao sensivel em um trecho extenso de codigo.
"""


def rabin_karp(texto, padrao, base=256, mod=101):
    n, m = len(texto), len(padrao)
    h = pow(base, m - 1, mod)
    hp = 0
    ht = 0
    ocorrencias = []

    for i in range(m):
        hp = (base * hp + ord(padrao[i])) % mod
        ht = (base * ht + ord(texto[i])) % mod

    for s in range(n - m + 1):
        if hp == ht and texto[s:s + m] == padrao:
            ocorrencias.append(s)
        if s < n - m:
            ht = (base * (ht - ord(texto[s]) * h) + ord(texto[s + m])) % mod
    return ocorrencias


if __name__ == "__main__":
    texto = "token=abc123;user=admin;token=abc123;scope=write"
    padrao = "token=abc123"
    print("Ocorrencias:", rabin_karp(texto, padrao))
