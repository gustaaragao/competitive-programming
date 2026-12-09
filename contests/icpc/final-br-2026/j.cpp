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
// const int MAXN = 2e5+5;

int r, c;

int randint(int a, int b) {
    if (a > b) swap(a, b);
    int rand = rng() % (b - a + 1); // [0, b - a]
    return rand + a; // [a, b]
}

bool ok(int x, int y) {
    int a[4] = {
        x*y,
        (r - x) * y,
        x*(c - y),
        (r - x)*(c - y)
    };

    for (int i = 0; i < 4; i++) {
        for (int j = i+1; j < 4; j++) {
            if (a[i] == a[j]) {
                return false;
            }
        }
    }

    return true;
}

void solve() {
    cin >> r >> c;
    int m = 1e6;
    while (m--) {
       int x = randint(1, r-1), y = randint(1, c-1);
       if (ok(x, y)) {
           cout <<  x << " " << y << endl;
           return;
       }
    }
    cout << "*" << endl;
}

signed main() {
    ios_base::sync_with_stdio(0);cin.tie(0);
    cout.precision(10); cout.setf(ios::fixed);
    int tc = 1;
    // cin >> tc;
    while (tc--) solve();
}
