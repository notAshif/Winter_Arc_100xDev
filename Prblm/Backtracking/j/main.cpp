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

char getchar(int id)
{
    return 'a' + (id - 1);
}

void f(int n, int idx, string digits_str, vector<char> &curr, vector<vector<char>> &ans)
{

    if (idx == n)
    {
        ans.push_back(curr);
        return;
    }

    // take one digits
    int num1 = digits_str[idx] - '0';
    if (num1 >= 1 && num1 <= 9)
    {
        curr.push_back(getchar(num1));
        f(n, idx + 1, digits_str, curr, ans);
        curr.pop_back();
    }

    // take two digits
    int num2 = 0;
    if (idx + 1 < n)
    {
        num2 = (digits_str[idx] - '0') * 10 + (digits_str[idx + 1] - '0');

        if (num2 >= 10 && num2 <= 26)
        {
            curr.push_back(getchar(num2));
            f(n, idx + 2, digits_str, curr, ans);
            curr.pop_back();
        }
    }
}

void solve()
{
    string s;
    cin >> s;

    int n = s.size();

    vector<char> curr;
    vector<vector<char>> ans;

    
    f(n, 0, s, curr, ans);
    
    cout << ans.size() << nl;
    for(auto &v: ans){

        for(auto x: v){
            cout << x;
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