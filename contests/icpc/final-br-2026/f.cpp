#include <bits/stdc++.h>
using namespace std;
#define ff first
#define ss second
#define pb push_back
#define int long long
#define endl '\n' //<< flush
#define sz(x) (int) (x).size()
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define dbg(x) cerr << #x << " = " << x << endl
#define pdbg(x) cerr << #x << " = " << x.ff << "," << x.ss << endl
#define uniq(v) sort(all(v)); v.erase(unique(all(v)), v.end())
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
typedef long long ll;
typedef long double ld;
typedef pair<int, int> pi;
const ld EPS = 1e-9;
const int MOD = 1e9 + 7; // 998244353;
const int INF = 0x3f3f3f3f;
const ll LINF = 0x3f3f3f3f3f3f3f3fll;
const int MAXN = 2e5+5;

void solve() {
    int n; cin >> n;
    vector<int> v(n);
    for (auto &x : v) cin >> x;

    // remove repetições consecutivas
    vector<int> v2; v2.pb(v[0]);
    for (int i = 1; i < n; i++) {
        if (v[i-1] != v[i]) v2.pb(v[i]);
    }

    int cnt[MAXN] = {0};
    cnt[v[0]]++, cnt[v[n-1]]++;
    for (int i = 1; i < sz(v2)-1; i++) {
        if (v2[i-1] == v2[i+1]) 
            cnt[v2[i]] += 2;
        else 
            cnt[v2[i]]++;
    }

    int mx = 0, a = -1;
    for (int i = 1; i <= n; i++) {
        if (cnt[i] > mx) {
            mx = cnt[i];
            a = i;
        }
    }

    // remove o a
    vector<int> v3;
    for (auto x : v2) {
        if (x != a) v3.pb(x); 
    }
    
    int ans = 0;
    for (int i = 1; i < sz(v3); i++) {
        if (v3[i-1] != v3[i]) ans++;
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
