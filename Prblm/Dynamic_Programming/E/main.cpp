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

int f(int i, int j, vector<vector<int>> &grid, vector<vector<int>> &dp){ 
    if(i >= grid.size() or j >= grid[0].size()) return LLONG_MAX;
    if(i == grid.size() - 1 and j == grid[0].size() - 1) return grid[i][j];

    if(dp[i][j] != -1) return dp[i][j];

    return dp[i][j] = grid[i][j] + min(f(i, j+1, grid, dp), f(i+1, j, grid, dp));
}


void solve() {
    int n, m;
    cin >>n >> m;

    vector<vector<int>> grid(n, vector<int>(m));
    for(int i = 0; i < n; i++){
        for(int j = 0; j <m ;j++){
            cin >>grid[i][j];
        }
    }
    vector<vector<int>> dp(n, vector<int>(m, -1));
    cout << f(0, 0, grid, dp) << nl;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}