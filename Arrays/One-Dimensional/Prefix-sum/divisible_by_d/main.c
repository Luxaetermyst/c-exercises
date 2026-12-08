/*
Problem:
    Given an integer array A of n elements, count the number of
    non-empty subarrays whose sum is divisible by d.

    Input : the first line contains 2 integers n, d
            the second line contains n integers A_i
    Output: one integer, the number of satisfied subarrays
    Constraints: 1 <= n, d <= 10^5, |A_i| <= 10^9

Solution:
    Let A[i] be the remainder (mod d) of the prefix sum of the first i
    elements (A[0] = 0).
    The subarray (l, r] has a sum divisible by d exactly when the prefix
    sums at l and r have the same remainder, i.e. A[l] == A[r], so we
    count pairs l < r with A[l] == A[r].
    Each step computes A[i] = ((A[i-1] + x) % d + d) % d so that
    negative values are handled. A[i] always lies in [0, d-1], so it
    never overflows and can be used directly as an array index.
    Use D[r] to store how many times remainder r appears
    (A[0] = 0 included, so D[0] starts at 1).
    A remainder that appears c times forms c * (c - 1) / 2 pairs, so the
    answer is the sum of this over all remainders.

Complexity:
    Time : O(n + d).
    Space: O(n + d).
*/
#include <stdio.h>
#include <stdlib.h>
int main(void)
{
    int n, d;
    scanf("%d %d", &n, &d);
    long long *A = malloc((n+1) * sizeof(long long));
    A[0] = 0;
    long long *D = malloc((d) * sizeof(long long));
    
    for (int i = 0; i<d; i++)
    {
        D[i] = 0;
    }
    D[0]++;
    for (int i = 1; i<n+1; i++)
    {
        long long x;
        scanf("%lld", &x);
        A[i] =  ((A[i-1] + x)%d+d)%d;
        D[A[i]]++;
    }
    long long count = 0;
    for (int i = 0; i<d; i++)
    {
        count += D[i]*(D[i]-1)/2;
    }
    printf("%lld\n", count);
    free(A);
    free(D);
    return 0;
}