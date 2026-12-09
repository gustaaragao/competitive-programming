#include <bits/stdc++.h>
using namespace std;
#define ff first
#define ss second
#define pb push_back
#define int long long
#define endl '\n' //<< flush
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define dbg(x) cerr << #x << " = " << x << endl
#define pdbg(x) cerr << #x << " = " << x.ff << "," << x.ss << endl
#define uniq(v) sort(all(v)); v.erase(unique(all(v)), v.end())
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
typedef long long ll;
typedef long double ld;
typedef pair<int, int> pi;
// const ld EPS = 1e-9;
// const int MOD = 1e9 + 7; // 998244353;
// const int INF = 0x3f3f3f3f;
// const ll LINF = 0x3f3f3f3f3f3f3f3fll;
const int MAXN = 2e5+5;

int n, d, total, xx[MAXN], yy[MAXN], w[MAXN], ww[MAXN], c1[MAXN], c2[MAXN], id[MAXN], bit[MAXN];

// query do prefixo a[0] + a[1] + ... + a[r]
int qry(int r) {
    int ans = 0;
    for (int i = r + 1; i > 0; i -= i & -i) // i & -i retorna os bits menos signativos de i 
        ans += bit[i];
    return ans;
}
// atualiza o valor a[r] += x
void add(int r, int x) {
    for (int i = r + 1; i <= n; i += i & -i) bit[i] += x;
}

void solve() {
    cin >> n >> d;
    for (int i = 0; i < n; i++) {
        cin >> xx[i] >> yy[i] >> w[i];
    }
    iota(c1, c1+n, 0);
    iota(c2, c2+n, 0);
    sort(c1, c1+n, [](int i, int j){
        int dx_i = xx[i], dy_i = yy[i];
        int dx_j = xx[j], dy_j = yy[j];
        return dx_i * dy_j > dx_j * dy_i;
    });
    sort(c2, c2+n, [](int i, int j){
        int dx_i = llabs(d - xx[i]), dy_i = yy[i];
        int dx_j = llabs(d - xx[j]), dy_j = yy[j];
        return dx_i * dy_j > dx_j * dy_i;
    });

    // mapeia os ids (id[original] = novo_id)
    for (int i = 0; i < n; i++) {
        id[c1[i]] = i;
        ww[i] = w[c1[i]];
        c1[i] = i;
    }
    for (int i = 0; i < n; i++) {
        c2[i] = id[c2[i]];
    }

    for (int i = 0; i < n; i++) {
        cerr << c1[i] << " ";
    }
    cerr << endl;
    for (int i = 0; i < n; i++) {
        cerr << c2[i] << " ";
    }
    cerr << endl;

    int ans = 0;
    for (int i = 0; i < n; i++) {
        ans += (total - qry(c2[i]-1)) * ww[c2[i]];
        
        add(c2[i], ww[c2[i]]);

        total += ww[c2[i]];
    }
    cout << ans << endl;
}

signed main() {
    ios_base::sync_with_stdio(0);cin.tie(0);
    cout.precision(10); cout.setf(ios::fixed);
    int tc = 1;
    // cin >> tc;
    while (tc--) solve();
}
