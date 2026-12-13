import sys

def processar(acc, op):
    _, _, a, simb, b = op.split()
    if simb == '+':
        b = int(b)
        return acc + b
    if simb == '-':
        a = int(a)
        return a - acc

    return acc

def parte1(entrada):
    acc = 2026
    for i, e in enumerate(entrada):
        if 'if' in e:
            op, cond = e.split('if')
            _, simb, valor = cond.split()
            valor = int(valor)

            if simb == '>':
                if acc > valor:
                    acc = processar(acc, op)
            else:
                if acc < valor:
                    acc = processar(acc, op)
        else:
            acc = processar(acc, e)
        # print(f"Operação: {e} ---> Acc: {acc}")

    return acc

# Inversa das operações
# atual = antigo + x --> antigo = atual - x
# atual = x - antigo --> antigo = x - atual

# Inversa condição
# O valor anterior é verdadeira para a condição?
# Caso verdadeiro, 
# Caso falso     , 

def rec(atual, i, entrada):
    e = entrada[i]
    
    # Caso base
    if i == 0:
        ...

    return 0

def parte2(entrada):
    return rec(2026, len(entrada) - 1, entrada)

def main():
    entrada = entrada = sys.stdin.read().splitlines()

    ans1 = parte1(entrada)
    print("Parte 1: ", ans1)

    ans2 = parte2(entrada)
    print(ans2)

if __name__ == '__main__':
    main()