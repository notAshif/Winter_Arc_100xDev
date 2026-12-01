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

int f(int n, vector<int> &dp){

    if(n==0) return 1;
    if(n==1) return 2;

    if(dp[n] != -1) return dp[n];

    // //not pick
    // int ans1 = f(n-1);

    // //pick
    // int ans2 = f(n-2);

    return dp[n]=(f(n-1, dp) + f(n-2, dp)) %MOD;
}

void solve() {
    int n;
    cin >> n;

    vector<int> dp(n+1, -1);

    cout << f(n, dp) << nl;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}