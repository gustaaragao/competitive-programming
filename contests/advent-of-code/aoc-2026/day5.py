from collections import deque

def calcular(op, v):
    novo = 0
    if op == "[bksp]":
        if (len(str(v)) == 1): 
            novo = 0
        else:
            novo = int(str(v)[:-1])
    elif op == "[oct]":
        novo = int(oct(v)[2:])
    elif "->" in op:
        a, b = op.split("->")
        a = a[1:]
        b = b[:-1]
        copia = str(v)
        copia = copia.replace(a, b)
        novo = int(copia)
    elif "/" in op:
        num = int(op[2:-1])
        novo = v // num
    elif "*" in op:
        num = int(op[2:-1])
        novo = v * num
    else: # [A]
        a = op[1:-1]
        novo = int(str(v) + a) if v != 0 else int(a)
    
    # return novo
    if len(str(novo)) > 4:
        return v
    else:
        return novo
    
def gerar(entrada, k, atual, valores):
    if len(atual) == k:
        v = 0

        for op in atual:
            v = calcular(op, v)

        valores.append(v)
        
        return

    for op in entrada:
        atual.append(op)
        gerar(entrada, k, atual, valores)
        atual.pop()

def main():
    entrada = input().split()

    valores = []
    
    # for k in range(1, 4):
    #     gerar(entrada, k, [], valores)
    
    vis = {0}
    
    q = deque()
    q.append(0)
    
    while len(q) != 0:
        v = q.popleft()
        
        for op in entrada:
            novo = calcular(op, v)
            
            if novo not in vis:
                vis.add(novo)
                q.append(novo)
                valores.append(novo)
                
    
    valores = set(valores)
    
    print("ans =", sum(valores))
    
    
if __name__ == '__main__':
    main()
