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

void solve() {
    int n;
    cin >> n;

    vector<int> dp(n+1, -1);
    function<int(int)> f = [&](int x) -> int{
        if(x ==0) return 0;
        if(x ==1 || x==2) return 1;

        if(dp[x] != -1){
            return dp[x];
        }

        return (n >=3 ? dp[x] = (f(x-1)+f(x-2)+f(x-3)) % MOD : 0);
    };

    cout<< f(n) << nl;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}