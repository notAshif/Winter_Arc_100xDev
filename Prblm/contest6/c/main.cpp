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

int dp[1005][1005];

int f(int n, int i, int j, vector<vector<int>> &grid){

    if(i == n-1) return grid[i][j];

    int ans1=-INF;
    int ans2=-INF;
    int ans3=-INF;

    if(dp[i][j] != -1) return dp[i][j];
    
    ans1 = f(n, i+1, j, grid);
    ans2 = f(n, i+1, j+1, grid);

    if(j > 0){
        ans3 = f(n, i+1, j-1, grid);
    }

    return dp[i][j]=grid[i][j]+max({ans1, ans2, ans3});
}

void solve() {
    int n;
    cin >> n;

    memset(dp, -1, sizeof(dp));

    vector<vector<int>> grid(n);
    for(int i = 0; i <n; i++){
        grid[i].resize(n+1);

        for(int j = 0; j < i+1; j++){
            cin >> grid[i][j];
        }
    }

    cout << f(n, 0, 0, grid);
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}