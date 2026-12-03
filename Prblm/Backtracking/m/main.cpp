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


bool isSafe(vector<string> &board, int row, int n, int col){
    
    for(int dy = -1; dy <= 1; dy++){

        int dx = -1;

        int x = row;
        int y = col;
        while(x >= 0 and y >= 0 and y < n){
            if(board[x][y] == 'Q') return false;
    
            x+=dx;
            y+=dy;
        }
    }

    return true;

}

void f(int n, int row, vector<string> &board, vector<vector<string>> &ans){
    if(row == n){
        ans.push_back(board);
        return;
    }

    for(int col = 0; col < n; col++){
        if(isSafe(board, row, n, col)){
            board[row][col] = 'Q';
            f(n, row+1, board, ans);
            board[row][col] = '.';
        }
    }
}

void solve() {
    int n;
    cin >> n;

    vector<string> board(n, string(n, '.'));
    vector<vector<string>> ans;

    f(n, 0, board, ans);

    cout << ans.size() << nl;

    for(auto &v: ans){
        for(auto x: v){
            cout << x << nl;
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