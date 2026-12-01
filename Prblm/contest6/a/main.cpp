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

int f(int n, int idx, vector<int> &a,vector<int> &dp){

    if(idx >= n) return 0;

    if(dp[idx] != -1) return dp[idx];

    //not pick
    int ans1 = f(n, idx+1, a, dp);

    //pick
    int ans2 = a[idx]+f(n, idx+2, a, dp);

    return dp[idx]=max(ans1, ans2);
}

void solve() {
    int n;
    cin >> n;

    vector<int> a(n);
    for(int i = 0; i < n; i++) cin >> a[i];

    vector<int> dp(n+1, -1);

    cout << f(n, 0, a, dp) << nl;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}