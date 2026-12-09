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
    string s; cin >> s;
    int pos = 0, ans = 0;
    string pattern = "roygbv";

    // for (auto c : s) {
    //     int fim = pattern.find(c);
    //     int d = (fim - pos + 5) % 6 + 1;
    //     ans += d;
    //     pos = fim;
    // }
    
    int cnt[6] = {0};
    for (auto c : s) cnt[pattern.find(c)]++;
    
    for (int i = 0; i < sz(s); i++) {
        for (int d = 6; d >= 1; d--) {
            int nxt = (pos + d) % 6;
            if (cnt[nxt] > 0) {
                ans += d;
                cnt[nxt]--;
                pos = nxt;
                break;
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
