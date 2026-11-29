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
    int q;
    cin >> q;

    vector<int> queries(q);
    int mx = 0;

    for(int i = 0; i <q;i++){
        cin >> queries[i];
        mx = max(mx, queries[i]);
    }

    vector<int> d(mx+1, 0);
    for(int i = 1; i <= mx; i++){
        for(int j = i; j <= mx; j+=i){
            d[j]++;
        }
    }

    int mx2 = *max_element(d.begin(), d.end());
    vector<bool> prime(mx2+1, true);

    // for(int i = 1; i <= mx2; i++){
    //     prime[i] = true;
    // }

    prime[0] = false;
    if(mx >= 1) prime[1] = false;

    for(int i = 2; i * i <= mx2; i++){
        if(prime[i]){
            for(int j = i*i; j <= mx2; j += i){
                prime[j] = false;
            }
        }
    }
    for(auto &v: queries){
        cout << (prime[d[v]] ? "YES" : "NO") << nl;
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}