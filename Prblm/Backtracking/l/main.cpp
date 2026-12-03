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


void f(int n, int x, int y, vector<vector<int>> &grid, vector<string> &curr, vector<vector<string>> &ans){

    if(x >= n || y >= n || x < 0 || y < 0){
        return;
    }

    if(grid[x][y] == 0){
        return;
    }

    if(x == n-1 && y == n-1){
        ans.push_back(curr);
        return;
    }

    grid[x][y] = 0;

    //Down
    curr.push_back("D");
    f(n, x+1, y, grid, curr, ans);
    curr.pop_back();

    //left
    curr.push_back("L");
    f(n, x, y-1, grid, curr, ans);
    curr.pop_back();
    
    //Right
    curr.push_back("R");
    f(n, x, y+1, grid, curr, ans);
    curr.pop_back();


    //Up
    curr.push_back("U");
    f(n, x-1, y, grid, curr, ans);
    curr.pop_back();


    grid[x][y] = 1;

}

void solve() {
    int n;
    cin >> n;

    vector<vector<int>> grid(n, vector<int>(n));
    for(int i = 0; i < n;i++){
        for(int j = 0; j <n; j++){
            cin >> grid[i][j];
        }
    }

    vector<string> curr;
    vector<vector<string>> ans;
    
    f(n, 0, 0, grid, curr, ans);

    cout << ans.size() << nl;

    for(auto &v: ans){
        for(auto x: v){
            cout << x;
        }
        cout << nl;
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}