#include <bits/stdc++.h>
using namespace std;

// ===================== Implement this =====================
class Solution
{
public:
    vector<string> findPaths(vector<vector<int>> &grid, int x, int y, vector<string> &curr, vector<vector<string>> &ans)
    {
        const int rows = static_cast<int>(grid.size());
        const bool root = (x == 0 && y == 0 && curr.empty());

        if (rows == 0 || x < 0 || x >= rows || y < 0 ||
            y >= static_cast<int>(grid[x].size()) || grid[x][y] != 0)
        {
            return {};
        }

        const int cols = static_cast<int>(grid[0].size());
        if (cols == 0 || y >= cols)
        {
            return {};
        }

        if (x == rows - 1 && y == cols - 1)
        {
            ans.push_back(curr);
        }
        else
        {
            if (y + 1 < cols && grid[x][y + 1] == 0)
            {
                curr.push_back("R");
                findPaths(grid, x, y + 1, curr, ans);
                curr.pop_back();
            }

            if (x + 1 < rows && y < static_cast<int>(grid[x + 1].size()) && grid[x + 1][y] == 0)
            {
                curr.push_back("D");
                findPaths(grid, x + 1, y, curr, ans);
                curr.pop_back();
            }
        }

        if (!root)
        {
            return {};
        }

        vector<string> result;
        result.reserve(ans.size());
        for (const auto &path : ans)
        {
            string encoded;
            for (const string &step : path)
            {
                encoded += step;
            }
            result.push_back(encoded);
        }
        return result;
    }
};

// ===================== I/O driver (do not modify) =====================
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vector<int>> grid(n, vector<int>(m));
    for (auto &row : grid)
        for (auto &x : row)
            cin >> x;
    Solution sol;
    vector<string> curr;
    vector<vector<string>> ans;
    vector<string> res = sol.findPaths(grid, 0, 0, curr, ans);
    for (auto &p : res)
        cout << p << "\n";
    return 0;
}
