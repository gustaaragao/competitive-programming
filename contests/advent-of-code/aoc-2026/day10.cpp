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

typedef long long ll;
typedef pair<int, int> pi;

const int INF = 0x3f3f3f3f;
const ll LINF = 0x3f3f3f3f3f3f3f3fll;

const pi MOV[4] = {
    {1, 0}, {0, 1}, {-1, 0}, {0, -1}
};

int n, m;
vector<int> cnt;
vector<string> mat;
vector<vector<int>> dist;

bool valid(int i, int j) {
    return i>=0 and i<n and j>=0 and j<m and mat[i][j] != '#';
}

void bfs(pi s) {
    queue<pi> q;
    q.push(s); 
    dist[s.ff][s.ss] = 0;
    while (!q.empty()) {
        auto [i, j] = q.front(); q.pop();
        for (auto [di, dj] : MOV) {
            int ni = i+di, nj = j+dj;
            if (valid(ni, nj) and dist[ni][nj] == INF) {
                q.push({ni, nj}); 
                dist[ni][nj] = dist[i][j] + 1;
            }
        } 
    }
}

void processar() {
    n = sz(mat), m = sz(mat[0]);

    queue<pi> q;
    vector<pi> destinos; 
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (mat[i][j] == '@') {
                q.push({i, j});
            } else if (mat[i][j] == 'S') {
                destinos.pb({i, j});
            }
        }
    }
    
    
    int acc = 0;
    while (!q.empty()) {
        dist = vector<vector<int>>(n, vector<int>(m, INF));
        
        pi s = q.front(); q.pop();
        
        bfs(s);
        
        for (auto [i, j] : destinos) {
            if (dist[i][j] != INF) {
                acc += dist[i][j];
            }
        }
    }

    cnt.pb(acc);

    mat.clear();
}

void solve() {
    string s;
    while (getline(cin, s)) {
        if (s != "") {
            mat.pb(s);
        } else {
            processar();
        }
    }

    processar();

    cout << "Etapa 1:" << endl;
    int ans1 = 1;
    for (auto x : cnt) {
        cout << "x: " << x << endl;
        ans1 *= x;
    }
    cout << ans1 << endl;

    cout << "Etapa 2:" << endl;
    int ans2 = 1;
    for (auto x : cnt) {
        cout << "x: " << x << endl;
        ans2 *= x;
    }
    cout << ans2 << endl;

}

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    cout.precision(10); cout.setf(ios::fixed);
    // pre();
    int tc = 1;
    // cin >> tc;
    while (tc--) solve();
}
