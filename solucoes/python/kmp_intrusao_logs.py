"""
Autor: Luiz Tiago Wilcke
Problema: localizar uma assinatura de intrusao em logs de rede.
"""


def construir_lps(padrao):
    lps = [0] * len(padrao)
    comprimento = 0
    i = 1
    while i < len(padrao):
        if padrao[i] == padrao[comprimento]:
            comprimento += 1
            lps[i] = comprimento
            i += 1
        elif comprimento:
            comprimento = lps[comprimento - 1]
        else:
            lps[i] = 0
            i += 1
    return lps


def kmp(texto, padrao):
    lps = construir_lps(padrao)
    ocorrencias = []
    i = j = 0

    while i < len(texto):
        if texto[i] == padrao[j]:
            i += 1
            j += 1
        if j == len(padrao):
            ocorrencias.append(i - j)
            j = lps[j - 1]
        elif i < len(texto) and texto[i] != padrao[j]:
            if j:
                j = lps[j - 1]
            else:
                i += 1
    return ocorrencias


if __name__ == "__main__":
    log = "GET /index|OK|POST /login|OK|DROP TABLE users|ALERTA|PATCH /config"
    assinatura = "DROP TABLE"
    print("Ocorrencias da assinatura:", kmp(log, assinatura))
