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

    vector<int> spf(n+1);
    for(int i = 1; i <= n; i++){
        spf[i] = i;
    }

    for(int i = 2; i*i <= n; i++){
        if(spf[i] == i){
            for(int j = i*i; j <= n; j+=i){
                if(spf[j] == j) spf[j] = i;
            }
        }
    }

    int ans=0;
    
    for(int i = 2; i <= n; i++){

        int x = i;
        int cnt = 0;
        while(x > 1){
            int p = spf[x];
            cnt++;
    
            while(x % p == 0) x/=p;
        }
        
        if(cnt == 2){
            ans++;
        }
    }
    cout << ans << nl;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}