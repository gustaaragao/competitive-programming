#include <bits/stdc++.h>
using namespace std;
#define ff first
#define ss second
#define pb push_back
#define int long long
#define endl '\n' << flush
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
const int MAXN = 1e5 + 10;

int ok(string s) {
    int n = sz(s);
    // podemos só brutar todas as possibilidades de código inicial são poucas cores (6 ^ n)
    for (int k = 1; k <= n; k++) {
        vector<char> color(k, '#'); // # marca que o caracter não foi definido
        bool ok = true; 
        for (int i = 0; i < n; i++) {
            if (s[i] == '?') continue;
            int pos = i % k;
            if (color[pos] == '#') 
                color[pos] = s[i]; // defini o char de color[pos]
            else if (color[pos] != s[i]) { // possibilidade falhou
                ok = false;
                break;
            }

        }
        if (ok) return k;
    }
    return 0;
}

void solve() {
    int ans = 0;
    string s;
    // while (cin >> s) {
    //     ans += ok(s);
    // }
    string input = "";
    while (cin >> s) input += s;
    cout << input << endl;
    ans += ok(input);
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
