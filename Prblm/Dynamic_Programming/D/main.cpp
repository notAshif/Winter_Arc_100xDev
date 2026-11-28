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

int f(int dest, int pos, vector<int> &a, vector<int> &dp){
    if(pos == dest) return 1;
    if(pos > dest) return INT_MAX;

    if(dp[pos] != -1) return dp[pos];

    return dp[pos] = a[pos]+ min(f(dest, pos+1, a, dp), f(dest, pos+2, a, dp));
}       

void solve() {
    int n;
    cin >> n;
    
    vector<int> a(n+1);
    for(int i = 1; i <= n; i++){
        cin >> a[i];
    }

    if(n==1){
        cout << a[1] << nl;
        return;
    }

    vector<int> dp(n+1, -1);

    cout << (f(n+1, 0, a, dp)-1) <<nl;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}