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

int dp[1000][1000];

int f(string &s1, string &s2, int i, int j){
    if(i == s1.size() or j == s2.size()) return 0;
    
    if(dp[i][j] != -1) return dp[i][j];
    
    if(s1[i] == s2[j]){
        return dp[i][j] = 1+f(s1, s2, i+1, j+1);
    }
    
    int ans1 = f(s1, s2, i + 1, j);
    int ans2 = f(s1, s2, i, j+1);
    
    return dp[i][j] = max(ans1, ans2);
}

void solve() {
    string s, t;
    cin >> s >> t;

    memset(dp, -1, sizeof dp);

    cout << f(s, t, 0, 0);
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    solve();

    return 0;
}