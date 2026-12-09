/*
Problem:
    Given a 2D integer array A of size n x m. Find a submatrix with maximum sum.
    Input
        Line 1: two integers n, m (1 <= n, m <= 500)
        n following lines: the i-th line contains the m numbers of row i (|A[i][j]| <= 10^9)
    Output
        One integer: the maximum sum of a submatrix.
Solution:
    - Fix a pair of rows (i, j) with i <= j. The submatrix then spans rows i..j
      and some contiguous range of columns.
    - Column prefix sums: A[i][j] += A[i-1][j], so the sum of column k over rows i..j
      is A[j][k] - A[i-1][k].
    - Build P[k] = A[j][k] - A[i-1][k] for every column k. The problem becomes
      finding the maximum sum contiguous subarray of P (Kadane).
    - Kadane: cur = max(P[k], cur + P[k]), answer = max of all cur.
    - Row 0 and column 0 are padding (always 0), so the arrays are indexed from 1
      and sized (max + 1). Kadane starts from k = 1 to skip the padding cell P[0];
      otherwise an all-negative matrix would wrongly return 0.
    - The submatrix must be nonempty, so max starts at LLONG_MIN (not 0).
    - The maximum |sum| is 250000 * 10^9 = 2.5 * 10^14, which exceeds int,
      so use long long.
    - Arrays are allocated dynamically with calloc and freed at the end.
Complexity:
    - Time: O(n^2 * m).
    - Space: O(n * m).
*/
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

long long max_sum_subarray(long long *P, int n)
{
    long long max = LLONG_MIN;
    long long cur = 0;
    for (int i = 1; i<n; i++)
    {
        if(P[i] > cur + P[i])
        {
            cur = P[i];
        }
        else
        {
            cur = cur + P[i];
        }
        if(max < cur)
        {
            max = cur;
        }
    }
    return max;
}

int main(void)
{
    int n,m;
    scanf("%d %d", &n, &m);
    long long **A = (long long**)calloc(n+1, sizeof(long long *));
    for(int i = 0; i<n+1; i++)
    {
        A[i] = (long long*)calloc(m+1, sizeof(long long));
    }
    for(int i = 1; i<n+1; i++)
    {
        for(int j = 1; j<m+1; j++)
        {
            scanf("%lld", &A[i][j]);
            A[i][j] += A[i-1][j];
        }
    }

    long long *P = (long long*)calloc(m+1, sizeof(long long));
    long long max = LLONG_MIN;
    for (int i = 1; i<n+1; i++)
    {
        for (int j = i; j<n+1; j++)
        {
            for (int k = 0; k < m+1; k++)
            {
                P[k] = A[j][k] - A[i-1][k];
            }
            long long x = max_sum_subarray(P, m+1);
            if(x > max)
            {
                max = x;
            }
        }
    }
    printf("%lld", max);
    for(int i = 0; i<n+1; i++)
    {
        free(A[i]);
    }
    free(A);
    free(P);
    return 0;
}