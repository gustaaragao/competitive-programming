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
#define dbg(x) cout << #x << " = " << x << endl
#define pdbg(x) cout << #x << " = " << x.ff << "," << x.ss << endl
#define bdbg(x) cout << #x << " = " << bitset<32>(x) << endl
#define uniq(v) sort(all(v)); v.erase(unique(all(v)), v.end())
// mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
typedef long long ll;
typedef long double ld;
typedef pair<int, int> pi;
typedef pair<ll, ll> pll;
typedef vector<bool> vb;
typedef vector<int> vi;
typedef vector<ll> vll;
typedef vector<ld> vld;
typedef vector<pi> vpi;
typedef vector<pll> vpll;
const ld EPS = 1e-9;
const int MOD = 1e9 + 7; // 998244353;
const int INF = 0x3f3f3f3f;
const ll LINF = 0x3f3f3f3f3f3f3f3fll;
const int MAXN = 2e5 + 10;

void solve() {
    vector<string> mat;
    string s;
    while (cin >> s) mat.pb(s);

    int n = sz(mat), m = sz(mat[0]);
    
    auto valid = [&](int i, int j) {
        return i >= 0 and j >= 0 and i < n and j < m and mat[i][j] == '#'; 
    };

    int ans = 0;
    // quadrados normais (pt. 1)
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (mat[i][j] == '#') {
                for (int ii = i+1; ii < n; ii++) {
                    if (mat[ii][j] == '#') {
                        int dist = ii - i;
                        if (valid(i, j+dist) and valid(ii, j+dist)) ans++;
                    }
                }
            }
        }
    }
    // quadrados rotacionados
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (mat[i][j] == '#') {
                for (int ii = i+1; ii < n; ii++) {
                    for (int jj = j+1; jj < m; jj++) {
                        if (mat[ii][jj] == '#') {
                            int dx = jj - j, dy = ii - i;
                            int iii = i+dx, jjj = j-dy; 
                            if (valid(iii, jjj) and valid(iii+dy, jjj+dx)) ans++;
                        }
                    }
                }
            }
        }
    }

    cout << ans << endl;
}

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    cout.precision(10); cout.setf(ios::fixed);
    // pre();
    int tc = 1;
    // cin >> tc;
    while (tc--) solve();
}
