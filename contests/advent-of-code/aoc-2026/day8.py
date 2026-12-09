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


    print("Parte 2 = ")

if __name__ == '__main__':
    main()