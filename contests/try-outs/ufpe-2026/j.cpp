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

int a[MAXN];

int ask(int i, int j) {
    cout << "? " << i << " " << j << endl;
    int ans; cin >> ans;
    return ans;
}

void solve() {
    int n; cin >> n;

    int ans0 = ask(1, 2), ans1 = ask(1, 3), ans2 = ask(2, 3);
    a[1] = (ans0 + ans1 - ans2) / 2;
    a[2] = ans0 - a[1];
    a[3] = ans1 - a[1];
    
    for (int i = 4; i <= n; i++) {
        int ans = ask(1, i);
        a[i] = ans - a[1];
    }

    cout << "! ";
    for (int i = 1; i < n; i++) cout << a[i] << " ";
    cout << a[n] << endl;
}

signed main() {
    // ios_base::sync_with_stdio(0); cin.tie(0);
    // cout.precision(10); cout.setf(ios::fixed);
    // pre();
    int tc = 1;
    // cin >> tc;
    while (tc--) solve();
}
