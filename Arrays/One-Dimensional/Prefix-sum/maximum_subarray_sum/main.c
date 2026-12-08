/*
Problem:
    Given an array A of n integers, find the contiguous subarray
    with the maximum sum.

    Input : first line: n
            second line: n integers A_i
    Output: one integer, the maximum subarray sum
    Constraints: 1 <= n <= 10^5, |A_i| <= 10^9

Solution:
    Let P[i] be the prefix sum of the first i elements (P[0] = 0).
    The subarray (l, r] has sum P[r] - P[l], so for a fixed r we want
    the smallest P[l] with l < r.
    Scan r from 1 to n, keep minP = min(P[0..r-1]), and update
    the answer with P[r] - minP.
    The subarray must be non-empty, so initialize the answer to -infinity
    (all elements can be negative).

Complexity:
    Time : O(n).
    Space: O(1).
*/
#include<stdio.h>
#include<limits.h>
int main(void)
{
    int n;
    scanf("%d", &n);

    long long p = 0, minP = 0, ans = LLONG_MIN;

    for (int i = 0; i<n; i++)
    {
        long long x;
        scanf ("%lld", &x);
        p += x;
        if(p-minP > ans)
        {
            ans = p - minP;
        }
        if (minP < p)
        {
            minP = p;
        }
    }
    printf("%lld", ans);
    return 0;
}