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

/*
3
1: {1} -> 1
6: {1 2 3 6} -> 4
10: {1 2 5 10} -> 4

max(0, 1) -> 1
max(0, 6)

*/

const int MAXN = 1e+6;

void solve() {
    int q;
    cin >> q;

    vector<int> cnt(MAXN+1, 0);
    for(int i = 1; i <= MAXN; i++){
        for(int j = i; j <= MAXN; j+=i){
            cnt[j]++; 
        }
    }
    
    while(q--){
        int n;
        cin >> n;

        cout << cnt[n] << nl;
    }
    
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}