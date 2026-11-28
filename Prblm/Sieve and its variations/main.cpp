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
    int n, k;
    cin >>n >> k;

    vector<int> a(n);
    for(int i =0; i < n; i++){
        cin >> a[i];
    }

    unordered_map<int, int> freq;
    freq.reserve(2*n);

    int ans = 0;
    int sn = 0;
    for(int j = 0; j < n; j++){

        if(k == 0){
            if(a[j] ==0){
                ans += sn;
            }
        } else if(a[j] % k == 0){
            ans += freq[a[j]/k];
        }

        freq[a[j]]++;
        sn++;
    }   

    cout << ans << nl;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}