"""
Autor: Luiz Tiago Wilcke
Problema: encontrar a maior subsequencia comum entre duas versoes de documento.
"""


def lcs(a, b):
    dp = [[0] * (len(b) + 1) for _ in range(len(a) + 1)]
    for i in range(1, len(a) + 1):
        for j in range(1, len(b) + 1):
            if a[i - 1] == b[j - 1]:
                dp[i][j] = dp[i - 1][j - 1] + 1
            else:
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1])

    i, j = len(a), len(b)
    resposta = []
    while i > 0 and j > 0:
        if a[i - 1] == b[j - 1]:
            resposta.append(a[i - 1])
            i -= 1
            j -= 1
        elif dp[i - 1][j] >= dp[i][j - 1]:
            i -= 1
        else:
            j -= 1

    resposta.reverse()
    return "".join(resposta), dp[-1][-1]


if __name__ == "__main__":
    subseq, tamanho = lcs("ALGORITMOSEREDES", "ANALISEDEREDES")
    print("LCS:", subseq)
    print("Comprimento:", tamanho)
