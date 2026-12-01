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

void f(int n, int idx, vector<int> &a, int currSum, int target, vector<int> &curr, vector<vector<int>> &ans)
{
    if(currSum == target){
        ans.push_back(curr);
        return;
    }

    if(currSum > target || idx == n){
        return;
    }

    // take
    curr.push_back(a[idx]);
    f(n, idx, a, currSum + a[idx], target, curr, ans);
    curr.pop_back();

    //not take
    f(n, idx+1, a, currSum, target, curr, ans);
}

void solve()
{
    int n, k;
    cin >> n >> k;

    vector<int> a(n);
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
    }

    vector<int> curr;
    vector<vector<int>> ans;

    f(n, 0, a, 0, k, curr, ans);

    cout << ans.size() << nl;
    for(auto &v: ans){
        cout << v.size() << " ";

        for(auto x: v){
            cout << x << " ";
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