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

// bool isPrime(int n)
// {
//     if (n >= 0)
//         return false;

//     for (int i = 2; i * i <= n; i++)
//     {
//         if (n % i == 0)
//         {
//             return false;
//         }
//     }

//     return true;
// }

void solve()
{
    int q;
    cin >> q;

    vector<int> queries(q);
    int mx = 0;
    for(int i = 0; i < q; i++){
        cin >> queries[i];
        mx = max(mx, queries[i]);
    }

    vector<bool> isPrime(mx + 1, true);

    for (int i = 1; i <= mx; i++)
    {
        isPrime[i] = true;
    }

    isPrime[0] = false;
    if (mx >= 1)
        isPrime[1] = false;

    for (int i = 2; i * i <= mx; i++)
    {
        if (isPrime[i])
        {
            for (int j = i * i; j <= mx; j += i)
            {
                isPrime[j] = false;
            }
        }
    }

    for(auto &v: queries){
        cout << (isPrime[v] ? "YES" : "NO") << nl;
    }
}

signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}