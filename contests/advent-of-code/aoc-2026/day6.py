import sys
from math import sqrt
from collections import deque


def bfs(adj, v, u):
    vis = set()
    parent = dict()

    q = deque([v])
    vis.add(v)
    parent[v] = -1

    while q:
        atual = q.popleft()

        if atual == u:
            break

        for prox in adj[atual]:
            if prox not in vis:
                vis.add(prox)
                parent[prox] = atual
                q.append(prox)

    if u not in vis:
        return []

    # Reconstruindo o caminho
    caminho = []
    atual = u

    while atual != -1:
        caminho.append(atual)
        atual = parent[atual]

    caminho.reverse()

    return caminho


def construir_matriz(adj, dist, sz):
    mat = [[-1 for _ in range(sz)] for _ in range(sz)]

    # Encontrar as quinas
    quinas = []

    for v in adj:
        if len(adj[v]) == 2:
            quinas.append(v)

    c0 = quinas[0]

    # Encontrar as quinas adjacentes à primeira
    adjacentes = []

    for i in range(1, len(quinas)):
        q = quinas[i]

        if dist[c0][q] == sz - 1:
            adjacentes.append(q)

    c_dir = adjacentes[0]
    c_baixo = adjacentes[1]

    # Construir a primeira linha
    caminho = bfs(adj, c0, c_dir)

    for j in range(sz):
        mat[0][j] = caminho[j]

    # Construir a primeira coluna
    caminho = bfs(adj, c0, c_baixo)

    for i in range(sz):
        mat[i][0] = caminho[i]

    # Preencher o restante da matriz
    for i in range(1, sz):
        for j in range(1, sz):
            cima = mat[i - 1][j]
            esq = mat[i][j - 1]
            diag = mat[i - 1][j - 1]

            candidatos = []

            for u in adj[cima]:
                if u in adj[esq] and u != diag:
                    candidatos.append(u)

            mat[i][j] = candidatos[0]

    return mat


def rotacionar_90(mat):
    n = len(mat)
    m = len(mat[0])

    nova = [[0] * n for _ in range(m)]

    for i in range(n):
        for j in range(m):
            nova[j][n - 1 - i] = mat[i][j]

    return nova


def espelhar(mat):
    n = len(mat)
    m = len(mat[0])

    nova = [[0] * m for _ in range(n)]

    for i in range(n):
        for j in range(m):
            nova[i][m - 1 - j] = mat[i][j]

    return nova


def achar_pos(mat, valor):
    for i, row in enumerate(mat):
        for j, x in enumerate(row):
            if x == valor:
                return i, j

    return -1, -1


def orientacao_correta(mat, coord):
    sz = len(mat)
    r1, c1 = achar_pos(mat, 1)

    for node in [2, 3]:
        dx = coord[node][0] - coord[1][0]
        dy = coord[node][1] - coord[1][1]
        nr, nc = r1 + dx, c1 + dy

        if not (0 <= nr < sz and 0 <= nc < sz):
            return False

        if mat[nr][nc] != node:
            return False

    return True


def main():
    adj = dict()

    for linha in sys.stdin:
        v, uu = linha.split("-")
        v = int(v)
        uu = list(map(int, uu.split(",")))

        # Inicializando
        if v not in adj:
            adj[v] = set()

        for u in uu:
            if u not in adj:
                adj[u] = set()

        # Adicionando as arestas
        for u in uu:
            adj[v].add(u)
            adj[u].add(v)

    mn = (1 << 63) - 1  # LLONG_MAX
    ans = -1

    dist = dict()

    for st in adj.keys():
        # BFS
        vis = set()

        q = deque()
        q.append(st)
        vis.add(st)
        dist[st] = dict()
        dist[st][st] = 0

        while len(q) != 0:
            v = q.popleft()

            for u in adj[v]:
                if u not in vis:
                    vis.add(u)
                    q.append(u)
                    dist[st][u] = dist[st][v] + 1

        mx = 0

        for i in adj.keys():
            if dist[st][i] > mx:
                mx = dist[st][i]

        if mx < mn:
            mn = mx
            ans = st

    print("Parte 1 = ", ans)

    ## PARTE 2
    coord = dict()
    coord[1] = [47, 30]
    coord[2] = [29, 59]
    coord[3] = [56, 35]

    target = 2026

    sz = int(round(sqrt(len(adj))))
    mat = construir_matriz(adj, dist, sz)

    achou = False

    for _ in range(2):
        for _ in range(4):
            if orientacao_correta(mat, coord):
                achou = True
                break

            mat = rotacionar_90(mat)

        if achou:
            break

        mat = espelhar(mat)

    r1, c1 = achar_pos(mat, 1)
    rt, ct = achar_pos(mat, target)

    ans_x = coord[1][0] + (rt - r1)
    ans_y = coord[1][1] + (ct - c1)

    print(f"Parte 2 = {ans_x},{ans_y}")


if __name__ == "__main__":
    main()
