#include <bits/stdc++.h>
using namespace std;

// ===================== Implement this =====================
class Solution
{
public:
    int magicalDigit(long long n)
    {
        if (n < 10) return n;

        return n % 10 + magicalDigit(n / 10);
    }
    int digitalRoot(long long n)
    {
        if (n < 10)
            return n;

        return digitalRoot(magicalDigit(n));
    }
};

// ===================== I/O driver (do not modify) =====================
int main()
{
    long long n;
    cin >> n;
    Solution sol;
    cout << sol.digitalRoot(n) << "\n";
    return 0;
}