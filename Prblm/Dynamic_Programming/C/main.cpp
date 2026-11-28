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

int f(int n, int pos, vector<int> &dp)
{
    if (pos > n)
        return 0;
    if (pos == n)
        return 1;

    if (dp[pos] != -1)
        return dp[pos];

    return dp[pos] = (f(n, pos + 1, dp) + f(n, pos + 2, dp)) % MOD;
};

void solve()
{
    int n;
    cin >> n;

    vector<int> dp(n + 2, -1);
    // function<int(int)> f = [&](int pos) -> int
    // {
    //     if (pos > n)
    //         return 0;
    //     if (pos == n)
    //         return 1;

    //     if (dp[pos] != -1)
    //         return dp[pos];

    //     return dp[pos] = (f(pos + 1) + f(pos + 2)) % MOD;
    // };

    cout << f(n, 0, dp) << nl;
}

signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}