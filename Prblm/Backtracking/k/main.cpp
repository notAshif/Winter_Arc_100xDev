#include <bits/stdc++.h>
using namespace std;

#define int long long
#define nl '\n'

const int MOD = 1e9 + 7;
const int INF = 4e18;

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

#ifdef LOCAL
#define dbg(x) cerr << #x << " = " << (x) << nl
#else
#define dbg(x)
#endif

const int EMPTY = 1e9;

void f(int n, vector<int> &a, int idx, vector<int> &curr, vector<vector<int>> &ans){

    if(idx == n){
        ans.push_back(curr);
        return;
    }

    for(int i = 0; i < n; i++){
        if(curr[i] == EMPTY){
            curr[i] = a[idx];
            f(n, a, idx+1, curr, ans);
            curr[i] = EMPTY;
        }
    }
}

void solve() {
    int n;
    cin >> n;

    vector<int> a(n);
    for(int i = 0; i < n; i++) cin >> a[i];

    vector<int> curr(n, EMPTY);
    vector<vector<int>> ans;

    f(n, a, 0, curr, ans);

    cout << ans.size() << nl;

    for(auto &v: ans){
        for(auto x: v){
            cout << x << " ";
        }
        cout << nl;
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}