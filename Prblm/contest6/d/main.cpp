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

const int BUY = 0;
const int SELL = 1;

int dp[100][2][10001];

int f(int n, int idx, vector<int> &price, int ttype, int balance){
    if(idx == n) return 0;

    if(dp[idx][ttype][balance] != -1) return dp[idx][ttype][balance];

    //SKIP
    int ans1 = f(n, idx+1, price, ttype,balance);
    
    //BUY
    int ans2 = INT_MIN;
    if(ttype == BUY) {
        if(balance >= price[idx])
            ans2 = -price[idx]+f(n, idx+1, price, SELL, balance-price[idx]);
    } else {
        ans2 = price[idx]+f(n, idx+1, price, BUY, balance+price[idx]);
    }

    return dp[idx][ttype][balance]=max(ans1, ans2);
}

void solve() {
    int n, w;
    cin >> n >> w;

    memset(dp, -1, sizeof(dp));
    vector<int> price(n);
    for(int i = 0;i<n; i++){
        cin >> price[i];
    }
    
    cout << w+f(n, 0, price, BUY, w);
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}