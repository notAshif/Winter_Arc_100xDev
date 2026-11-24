#include <bits/stdc++.h>
using namespace std;

// ===================== Implement this =====================
class Solution
{
public:
    int uniqueValues(vector<int> &a, int idx, int value, unordered_set<int> &st)
    {
        if (a.empty())
            return 0;

        if(idx == (int)a.size()){
            st.insert(value);
            return (int)st.size();
        }

        uniqueValues(a, idx + 1, value + a[idx], st);
        uniqueValues(a, idx + 1, value - a[idx], st);

        return (int)st.size();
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
    unordered_set<int> st;
    cout << sol.uniqueValues(a, 1, 0, st) << "\n";
    return 0;
}
