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

void solve()
{
    int n = 1000000;

    vector<bool> isPrime(n + 1, true);
    set<int> st;

    isPrime[0] = false;
    isPrime[1] = false;
    for (int i = 2; i * i <= n; i++)
    {
        if (isPrime[i])
        {
            st.insert(i);
            for (int j = i * i; j <= n; j += i)
            {
                isPrime[j] = false;
            }
        }
    }

    for(int i = 2; i <= n; i++){
        if(isPrime[i]){
            st.insert(i);
        }
    }

    int x;
    cin >> x;
    int cnt = 0;
    for (int p : st)
    {

        if (p * p > x)break;
        if (x % p == 0)
        {
            cnt++;
            while (x % p == 0)
            {
                x /= p;
            }
        }
    }

    if(x > 1) cnt++;
    cout << cnt << nl;
}

signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}