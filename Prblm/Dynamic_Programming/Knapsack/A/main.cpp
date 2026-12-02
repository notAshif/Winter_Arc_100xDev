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

// int f(int n, int idx, int currWt, vector<int> &wt, vector<int> &cost, int capacity){

//     if(idx == n) return 0;

//     //not take
//     int ans1 = f(n, idx+1, currWt, wt, cost, capacity);

//     //take
//     int ans2 = 0;
//     if(currWt + wt[idx] <= capacity){
//         ans2 = cost[idx] + f(n, idx+1, currWt + wt[idx], wt, cost, capacity);
//     }

//     int total_weight = max(ans1, ans2);

//     return total_weight;
// }

void solve()
{
    int n, w;
    cin >> n >> w;

    vector<int> wt(n), cost(n);
    for (int i = 0; i < n; i++)
        cin >> wt[i];
    for (int i = 0; i < n; i++)
        cin >> cost[i];

    vector<vector<int>> dp(2, vector<int>(w + 1));

    
    for (int idx = n; idx >= 0; idx--)
    {
        for (int currWt = w; currWt >= 0; currWt--)
        {
            if (idx == n){
                dp[idx%2][currWt] = 0;
                continue;
            }

            // not take
            int ans1 = dp[(idx+1)%2][currWt];

            // take
            int ans2 = 0;
            if (currWt + wt[idx] <= w)
            {
                ans2 = cost[idx] + dp[(idx+1)%2][currWt+wt[idx]];
            }

            dp[idx%2][currWt] = max(ans1, ans2);
        }
    }
    cout << dp[0][0];
}

signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}