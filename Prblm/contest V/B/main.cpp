#include <bits/stdc++.h>
using namespace std;

// ===================== Implement this =====================
class Solution
{
public:
    int countZeroes(long long n)
    {
       if(n == 0) return 1;

       if( n < 10) return 0;
        
       return (n % 10 == 0) + countZeroes(n / 10);
    }
};

// ===================== I/O driver (do not modify) =====================
int main()
{
    long long n;
    cin >> n;
    Solution sol;
    cout << sol.countZeroes(n) << "\n";
    return 0;
}
