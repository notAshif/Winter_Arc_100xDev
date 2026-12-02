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

int dp[100][100][100];

int f(string &s1, string &s2, string &s3, int i, int j, int k){

    if(i == s1.size() or j == s2.size() or k == s3.size()) return 0;

    if(dp[i][j][k] != -1) return dp[i][j][k];

    if(s1[i] == s2[j] and s2[j] == s3[k]){
        return 1+f(s1, s2, s3, i + 1, j+1, k + 1);
    }

    int ans1 = f(s1, s2, s3, i+1, j, k);
    int ans2 = f(s1, s2, s3, i, j+1, k);
    int ans3 = f(s1, s2, s3, i, j, k+1);

    return dp[i][j][k]=max({ans1, ans2, ans3});

}

void solve() {
    string s1, s2, s3;
    cin >> s1 >> s2 >> s3;

    memset(dp, -1, sizeof dp);

    cout << f(s1, s2, s3, 0, 0, 0);
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}