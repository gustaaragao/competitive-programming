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

vector<string> mat;
void solve() {
    string s;
    while (cin >> s) {
        mat.pb(s);
    }
    
    for (auto x : mat) cout << x << endl;
}

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    cout.precision(10); cout.setf(ios::fixed);
    // pre();
    int tc = 1;
    // cin >> tc;
    while (tc--) solve();
}
