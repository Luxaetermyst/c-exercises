/*
Problem:
    Given an array A of n elements. Choose two non-overlapping, non-empty subarrays
    of A such that their sum is maximized. In other words, find four indices
    1 <= l <= r < i <= j <= n such that
    (A[l] + ... + A[r]) + (A[i] + ... + A[j]) is maximized.
    Input
        Line 1: an integer n (2 <= n <= 10^5)
        Line 2: n integers A[i] (|A[i]| <= 10^9)
    Output
        One line: the maximum sum.
Solution:
    - Kadane from both directions (A[i] is A[i-1] in the code):
      maxFromLeft[i]  = max sum of a non-empty subarray inside A[1..i],
      maxFromRight[i] = max sum of a non-empty subarray inside A[i..n].
    - cur = max sum of a subarray ending (or starting, in the right pass) exactly at i:
      cur = max(A[i], cur + A[i]), starting from cur = 0.
    - Split point i (1 <= i < n):
      answer = max of maxFromLeft[i] + maxFromRight[i+1].
    - The answer can reach about 2 * 10^14, so use long long.
Complexity:
    - Time: O(n).
    - Space: O(n).
*/

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
int main(void)
{
    long long n;
    scanf("%lld", &n);

    long long *A = malloc(n*sizeof(long long));
    for(int i = 0; i<n; i++)
    {
        scanf("%lld", &A[i]);
    }
    long long *maxFromLeft = malloc((n+2)*sizeof(long long));
    long long *maxFromRight = malloc((n+2)*sizeof(long long));

    maxFromLeft[0] = LLONG_MIN;
    maxFromRight[n+1] = LLONG_MIN;
    
    long long cur = 0;
    for (int i = 1; i<n+1; i++)
    {
        if(A[i-1] < A[i-1] + cur)
        {
            cur = A[i-1] + cur;
        }
        else
        {
            cur = A[i-1];
        }
        if(maxFromLeft[i-1] < cur)
        {
            maxFromLeft[i] = cur;
        }
        else
        {
            maxFromLeft[i] = maxFromLeft[i-1];
        }
    }
    cur = 0;
    for (int i = n; i>0; i--)
    {
        if(A[i-1] < A[i-1] + cur)
        {
            cur = A[i-1] + cur;
        }
        else
        {
            cur = A[i-1];
        }
        if (maxFromRight[i+1]<cur)
        {
            maxFromRight[i] = cur;
        }
        else
        {
            maxFromRight[i] = maxFromRight[i+1];
        }
    }
    long long max = LLONG_MIN;
    for (int i = 1; i < n; i++)
    {
        long long x = maxFromLeft[i] + maxFromRight[i+1];
        if(max < x)
        {
            max = x;
        }
    }
    printf("%lld", max);
    free(A);
    free(maxFromLeft);
    free(maxFromRight);


    return 0;
}