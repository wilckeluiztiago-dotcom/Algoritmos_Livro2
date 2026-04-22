"""
Autor: Luiz Tiago Wilcke
Problema: testar primalidade para geracao de chaves.
"""


def miller_rabin(n):
    if n < 4:
        return n in (2, 3)
    if n % 2 == 0:
        return False

    d = n - 1
    s = 0
    while d % 2 == 0:
        d //= 2
        s += 1

    for a in (2, 3, 5, 7, 11):
        if a >= n:
            continue
        x = pow(a, d, n)
        if x in (1, n - 1):
            continue
        for _ in range(s - 1):
            x = pow(x, 2, n)
            if x == n - 1:
                break
        else:
            return False
    return True


if __name__ == "__main__":
    for numero in (101, 1009, 65537, 99991, 104729):
        print(numero, "->", "provavelmente primo" if miller_rabin(numero) else "composto")
