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

int f(int i, int j, vector<vector<int>> &a, vector<vector<int>> &dp){

    if((size_t)i == a.size()-1) return a[i][j]; 

    if(dp[i][j] != -1) return dp[i][j];

    return dp[i][j] = a[i][j] + min(f(i+1, j, a, dp), f(i +1, j+1, a, dp));
}

void solve() {
    int n;
    cin >> n;

    vector<vector<int>> a(n);
    vector<vector<int>> dp(n);             
    for(int i = 0; i < n; i++){
        a[i].resize(i+1);
        dp[i].resize(i+1, -1);

        for(int j = 0; j < i+1;j++){
            cin >> a[i][j];
        }
    }

    cout << f(0, 0, a, dp) << nl;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}