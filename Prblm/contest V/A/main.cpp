#include <bits/stdc++.h>
using namespace std;

// ===================== Implement this =====================
class Solution
{
    void helper(vector<int> &a, int n, vector<int> &ans)
    {
        if(n==1) return;
        ans.push_back(a[n-1]);
        helper(a, n - 1, ans);
    }

    void forward(vector<int> &a, int i, vector<int> &ans)
    {
        if (i == (int)a.size()) return;
        ans.push_back(a[i]);
        forward(a, i+1, ans);
    }

public:
    vector<int> zigZag(vector<int> &a)
    {
        vector<int> ans;
        helper(a, (int)a.size(), ans);
        forward(a, 0, ans);
        return ans;
    }
};

// ===================== I/O driver (do not modify) =====================
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    for (auto &x : a)
        cin >> x;
    Solution sol;
    vector<int> res = sol.zigZag(a);
    for (int v : res)
        cout << v << " ";
    cout << "\n";
    return 0;
}