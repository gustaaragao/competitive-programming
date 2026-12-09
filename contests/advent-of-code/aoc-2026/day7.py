
import sys

def calcula(instrucao, coords, ops):
    while instrucao not in coords:
        for op in ops:
            if op[0] == "from":
                nome, origem, dx, dy = op[1:]
                if (nome not in coords) and (origem in coords):
                    x, y = coords[origem]
                    coords[nome] = [x + dx, y + dy]
            else:  # between
                nome, pt1, pt2 = op[1:]
                if (nome not in coords) and (pt1 in coords) and (pt2 in coords):
                    x1, y1 = coords[pt1]
                    x2, y2 = coords[pt2]

                    coords[nome] = [(x1 + x2) // 2, (y1 + y2) // 2]


def gauss(mat, ans):
    EPS = 1e-9
    INF = 2

    # quantidade de linhas
    n = len(mat)
    # quantidade de colunas
    m = len(mat[0])-1

    where = [-1 for _ in range(m)]

    col = 0
    row = 0
    while (col < m) and (row < n):
        sel = row

        for i in range(row, n):
            if abs(mat[i][col]) > abs(mat[sel][col]):
                sel = i

        if abs(mat[sel][col]) < EPS:
            col += 1
            continue

        mat[sel], mat[row] = mat[row], mat[sel]

        where[col] = row

        for i in range(n):
            if i != row:
                c = mat[i][col] / mat[row][col]

                for j in range(col, m + 1):
                    mat[i][j] -= mat[row][j] * c

        row += 1
        col += 1

    ans[:] = [0.0 for _ in range(m)]

    for i in range(m):
        if where[i] != -1:
            ans[i] = mat[where[i]][m] / mat[where[i]][i]

    for i in range(n):
        soma = 0

        for j in range(m):
            soma += ans[j] * mat[i][j]

        if abs(soma - mat[i][m]) > EPS:
            return 0

    for i in range(m):
        if where[i] == -1:
            return INF

    return 1


def main():
    coords = dict()
    var = set()
    ops = []

    for linha in sys.stdin:
        if "at" in linha:
            nome, _, _, xy = linha.split()
            x, y = xy.split(",")
            x = int(x)
            y = int(y)
            coords[nome] = [x, y]
            var.add(nome)

        elif "from" in linha:
            nome, _, xy, _, origem = linha.split()
            dx, dy = xy.split(",")
            dx = int(dx)
            dy = int(dy)
            if "\n" in origem:
                origem = origem[:-1]
            ops.append(["from", nome, origem, dx, dy])
            var.add(nome)
            var.add(origem)

        elif "between" in linha:
            nome, _, _, pt1, _, pt2 = linha.split()
            if "\n" in pt2:
                pt2 = pt2[:-1]
            ops.append(["between", nome, pt1, pt2])
            var.add(nome)
            var.add(pt1)
            var.add(pt2)

    # Parte 1
    calcula("SHOVEL", coords, ops)
    print(f"Parte 1 = {coords['SHOVEL'][0]},{coords['SHOVEL'][1]}")

    # Parte 2: Gaussian Elimination
    # Operação 1: Ax = x, Ay = y
    # 
    # Operação 2: Ax = Bx + dx -> Ax - Bx = dx
    #             Ay = By + dy -> Ay - By = dy 
    # 
    # Operação 3: Ax = (Bx + Cx) / 2 -> 2Ax - Bx - Cx = 0
    #             Ay = (By + Cy) / 2 -> 2Ay - By - Cy = 0 

    var = sorted(list(var))
    
    idx = {}
    for i, nome in enumerate(var):
        idx[nome] = i
    
    # Montar as matrizes
    mat_x = []
    mat_y = []

    m = len(var)

    # Operações do tipo 1
    for nome, xy in coords.items():
        x, y = xy
        i = idx[nome]

        mat_x.append([0 for _ in range(m+1)])
        mat_y.append([0 for _ in range(m+1)])

        # Ax = x
        mat_x[-1][i]  = 1
        mat_x[-1][-1] = x

        # Ax = x
        mat_y[-1][i]  = 1
        mat_y[-1][-1] = y
    
    for op in ops:
        if op[0] == "between":
            _, nome, pt1, pt2 = op
            i1 = idx[nome]
            i2 = idx[pt1]
            i3 = idx[pt2]

            # Ax = (Bx + Cx) / 2 -> 2*Ax - Bx - Cx = 0
            mat_x.append([0 for _ in range(m+1)])
            mat_y.append([0 for _ in range(m+1)])

            mat_x[-1][i1] = 2
            mat_x[-1][i2] = -1
            mat_x[-1][i3] = -1
            
            mat_y[-1][i1] = 2
            mat_y[-1][i2] = -1
            mat_y[-1][i3] = -1
        else:   # from
            _, nome, origem, dx, dy = op
            i1 = idx[nome]
            i2 = idx[origem]

            # Ax = Bx + dx -> Ax - Bx = dx
            mat_x.append([0 for _ in range(m+1)])
            mat_y.append([0 for _ in range(m+1)])

            mat_x[-1][i1] = 1
            mat_x[-1][i2] = -1
            mat_x[-1][-1] = dx

            mat_y[-1][i1] = 1
            mat_y[-1][i2] = -1
            mat_y[-1][-1] = dy
    
    ans_x = []
    ans_y = []

    res_x = gauss(mat_x, ans_x)
    res_y = gauss(mat_y, ans_y)

    for nome, i in idx.items():
        if nome not in coords:
            x = int(ans_x[i])
            y = int(ans_y[i])
            coords[nome] = [x, y]

    print(f"Parte 2 = {coords['X'][0]},{coords['X'][1]}")

if __name__ == "__main__":
    main()