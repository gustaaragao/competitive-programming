#include <bits/stdc++.h>
using namespace std;
#define ff first
#define ss second
#define pb push_back
#define int long long
#define endl '\n' // << flush
#define sz(x) (int)(x).size()
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()

typedef pair<int, int> pi;

const pi MOV[4] = {
    {-1, 0}, // Upper 
    {0, 1},  // Right
    {1, 0},  // Down
    {0, -1}, // Left
};

const char SIMBOLOS[] = {
    '|', '-', 'F', '7', 'L', 'J'
};

int n, m;
vector<string> mat;
map<char, vector<pi>> CONEXOES;
 
void pre() {
    CONEXOES['|'] = {{-1, 0}, {1, 0}}; // U, D
    CONEXOES['-'] = {{0, -1}, {0, 1}}; // L, R
    CONEXOES['F'] = {{1, 0}, {0, 1}}; // D, R
    CONEXOES['7'] = {{1, 0}, {0, -1}}; // D, L
    CONEXOES['L'] = {{-1, 0}, {0, 1}}; // U, R
    CONEXOES['J'] = {{-1, 0}, {0, -1}}; // U, L
}

bool valid(int i, int j) {
    return i >= 0 and j >= 0 and i < n and j < m 
        and mat[i][j] != '#';
}

bool temConexao(char c, int di, int dj) {
    for (auto [dx, dy] : CONEXOES[c]) {
        if (dx == di and dy == dj) {
            return true;
        }
    }

    return false;
}

bool conecta(int i, int j) {
    int qtd = 0;
    char escolhido = '?';

    for (auto c : SIMBOLOS) {
        bool ok = true;

        for (auto [di, dj] : MOV) {
            int ni = i + di;
            int nj = j + dj;
            
            bool liga = temConexao(c, di, dj);
            
            // Fora do tabuleiro
            if (!valid(ni, nj)) {
                if (liga) ok = false;
                continue;
            }

            char simb = mat[ni][nj];

            // Obstrução
            if (simb == '#') {
                if (liga) ok = false;
                continue;
            }
            
            // Vizinho desconhecido
            if (simb == '.') continue;

            // Verifica se o vizinho conecta de volta
            bool vizinhoLiga = temConexao(simb, -di, -dj);

            if (liga != vizinhoLiga) {
                ok = false;
                break;
            }
        }

        if (ok) {
            escolhido = c;
            qtd++;
        }
    }

    if (qtd == 1) {
        mat[i][j] = escolhido;
        return true;
    }
    return false;
}

int custo(char c) {
    if (c == '|') return 2;
    if (c == '-') return 3;
    if (c == 'F') return 5;
    if (c == '7') return 7;
    if (c == 'L') return 11;
    if (c == 'J') return 13;
    return 0;
}

void solve() {
    string s;
    while (cin >> s) {
        mat.pb(s);
    }
    n = sz(mat), m = sz(mat[0]);
    
    // Fila de índices pendentes
    queue<pi> q;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (mat[i][j] == '.') q.push({i, j});
        }
    }

    while (!q.empty()) {
        auto [i, j] = q.front(); q.pop();
        if (mat[i][j] != '.') continue;
        if (conecta(i, j)) {
            for (auto [di, dj] : MOV) {
                int ni = i+di, nj = j+dj;
                if (valid(ni, nj) and mat[ni][nj] == '.') 
                   q.push({ni, nj});
            }
        }
    }
    
    int ans1 = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            ans1 += custo(mat[i][j]) * (1 + i + 1000 * j);
        }
    }
    cout << "Parte 1: " << ans1 << endl;

    // Parte 2: Caminho Hamiltoniano???
}

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    cout.precision(10); cout.setf(ios::fixed);
    pre();
    int tc = 1;
    // cin >> tc;
    while (tc--) solve();
}
