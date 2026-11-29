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
    int q;
    cin >> q;

    vector<int> queries(q);
    int mx = 0;
    for (int i = 0; i < q; i++)
    {
        cin >> queries[i];
        mx = max(mx, queries[i]);
    }

    vector<bool> isPrime(mx + 1, true);
    vector<int> prime;

    isPrime[0] = false;
    isPrime[1] = false;
    for (int i = 2; i * i <= mx; i++)
    {
        if (isPrime[i])
        {
            prime.push_back(i);
            for (int j = i * i; j <= mx; j += i)
            {
                isPrime[j] = false;
            }
        }
    }

    for(int i = 0; i < q; i++)
    {
        int x = queries[i];
        for (int p : prime)
        {   
            if (p * p > x)
                break;
            if (x % p == 0)
            {
                int e = 0;
                while (x % p == 0)
                {
                    x /= p;
                    e++;
                }
                cout << p << "^" << e << " ";
            }
        }
        if(x > 1){
            cout << x << "^1";
        }
        cout << nl;
    }

}

signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}