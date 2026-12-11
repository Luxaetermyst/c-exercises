/*
Problem:
    Given an array A of n elements. Choose three non-overlapping, non-empty subarrays of A
    such that their sum is maximized.
    Input
        Line 1: an integer n (3 <= n <= 10^5).
        Line 2: n integers A[i] (0 <= |A[i]| <= 10^9).
    Output
        Print an integer, the maximum sum.
Solution:
- Dynamic Programming (Kadane's extension) with 6 states:
      cur1, cur2, cur3: max sum of 1, 2, or 3 subarrays ending at current index i.
      best1, best2, best3: max sum of 1, 2, or 3 subarrays completed up to index i.
- At each x = A[i], update in reverse order (3 -> 2 -> 1) to avoid overlapping:
      cur3 = max(cur3 + x, best2 + x); best3 = max(best3, cur3)  (i >= 2)
      cur2 = max(cur2 + x, best1 + x); best2 = max(best2, cur2)  (i >= 1)
      cur1 = max(x, cur1 + x);         best1 = max(best1, cur1)  (i >= 0)
- Initialize states to LLONG_MIN / 2 to forbid empty subarrays and prevent underflow.
- Maximum sum reaches 10^14, so use long long.
Complexity:
- Time: O(n).
- Space: O(1).
*/
#include <stdio.h>
#include <limits.h>

long long max(long long a, long long b)
{
    return (a>b) ? a:b;
}

int main(void)
{
    int n;
    scanf("%d", &n);
    long long cur1 = LLONG_MIN/2, cur2 = LLONG_MIN/2, cur3 = LLONG_MIN/2, 
    best1 = LLONG_MIN/2, best2 = LLONG_MIN/2, best3 = LLONG_MIN/2;
    for (int i = 0; i<n; i++)
    {
        long long x;
        scanf("%lld", &x);
        if(i>=2)
        {
            cur3 = max(cur3 + x, best2 + x);
            best3 = max(cur3, best3);
        }
        if(i>=1)
        {
            cur2 = max(cur2 + x, best1 + x);
            best2 = max(cur2, best2);
        }
        cur1 = (i==0) ? x : max(x, x+cur1);
        best1 = max(cur1, best1);
    }
    printf("%lld", best3);
    return 0;
}


