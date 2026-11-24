#include <bits/stdc++.h>
using namespace std;

// ===================== Implement this =====================
class Solution
{
public:
    vector<vector<int>> diceCombinations(int k)
    {
        vector<vector<int>> result;
        vector<int> current;
        current.reserve(max(k, 0));

        auto generate = [&](auto &&self, int remaining) -> void
        {
            if (remaining == 0)
            {
                result.push_back(current);
                return;
            }

            for (int face = 1; face <= 6 && face <= remaining; ++face)
            {
                current.push_back(face);
                self(self, remaining - face);
                current.pop_back();
            }
        };

        if (k >= 0)
            generate(generate, k);

        return result;
    }
};

// ===================== I/O driver (do not modify) =====================
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int k;
    cin >> k;
    Solution sol;
    vector<vector<int>> res = sol.diceCombinations(k);
    for (auto &seq : res)
    {
        for (size_t i = 0; i < seq.size(); i++)
            cout << (i ? " " : "") << seq[i];
        cout << "\n";
    }
    return 0;
}
