from math import isqrt

'''
Toda interação aumenta o tamanho da string em k*(k+1)/2, onde k = num do passo
Passo 1: 
abcde -> abcdea
Passo 2:
abcdea -> abcdeacb
Passo 3:
abcdeacb -> abcdeacbedc

Quantas interações (k) eu preciso para chegar em i?
'''


# get(i) retorna o caracter na posição i
def get(i, seed):
    n = len(seed)
    if (0 <= i <= n-1):
        return seed[i]

    # Quantos passos
    delta = 1 + 8 * (i - n)
    k = (1 + isqrt(delta)) // 2

    # Tamanho da string antes do passo k (ou seja, com k-1 passos)
    n_k = n + (k - 1) * k // 2

    offset = i - n_k
    j = (2 * k - 2) - offset

    return get(j, seed)

def main():
    _, seed = input().split()
    _, _, st = input().split()
    _, _, sz = input().split()
    st = int(st)
    sz = int(sz)
    s = seed
    i = 0
    w = 1
    while len(s) < st + sz - 1:
        x = s[i:i+w]
        s += x[::-1]
        i += 1
        w += 1

    print("Parte 1 = ", s[(st-1):(st-1)+sz])

    # Parte 2
    st += 100000000000000
    ans2 = ""
    for i in range(st-1, st-1+sz):
        ans2 += get(i, seed)

    print("Parte 2 = ", ans2)

if __name__ == '__main__':
    main()