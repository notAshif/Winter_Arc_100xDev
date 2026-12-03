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

bool isSafe(int row, int col, vector<string> &board, char val){

    for(int i = 0; i < 9; i++){

        if(board[row][i] == val){
            return false;
        }

        if(board[i][col] == val){
            return false;
        }
    }


    int startRow = (row/3)*3;
    int startCol = (col/3)*3;

    for(int i = startRow; i < startRow+3; i++){
        for(int j = startCol; j < startCol+3; j++){
            if(board[i][j] == val){
                return false;
            }
        }
    }

    return true;
}

void f(int i, int j, vector<string> &board, vector<vector<string>> &ans)
{
    if(!ans.empty()) return;

    if (i == 9)
    {
        ans.push_back(board);
        return;
    }

    if (j == 9)
    {
        f(i+1, 0, board, ans);
        return;
    }

    if (board[i][j] != '.')
    {
        f(i, j+1, board, ans);
        return;
    }
    for (char val = '1'; val <= '9'; val++)
    {
        if (isSafe(i, j, board, val))
        {
            board[i][j] = val;
            f(i + 1, j, board, ans);
            board[i][j] = '.';
        }
    }
}

void solve()
{
    int n = 9;

    vector<string> board(n);
    for (int i = 0; i < n; i++)
    {
        cin >> board[i];
    }

    vector<vector<string>> ans;

    f(0, 0, board, ans);

    if(!ans.empty()){
        for(auto &v: ans){
            cout << v << nl;
        }
    }

}

signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}