/*
Problem:
    Given a 2D integer array A of size n x m and q queries (a, b, c, d).
    For each query, calculate the sum of the subarray with upper-left corner (a, b)
    and lower-right corner (c, d).
    Input
        Line 1: three integers n, m, q (1 <= n, m <= 1000; 1 <= q <= 10^5)
        n following lines: the i-th line contains the m numbers of row i (1 <= A[i][j] <= 10^9)
        q following lines: each line contains 4 integers a, b, c, d
    Output
        q lines: the i-th line is the answer for query i.
Solution:
    - 2D prefix sums: A[i][j] = sum of the subarray from (1, 1) to (i, j).
    - Build: A[i][j] = A[i-1][j] + A[i][j-1] - A[i-1][j-1] + x
      (subtract A[i-1][j-1] because it is counted twice).
    - Row 0 and column 0 stay 0, so the arrays are indexed from 1 and sized (max + 1).
    - Query (a, b, c, d):
      answer = A[c][d] - A[a-1][d] - A[c][b-1] + A[a-1][b-1].
    - The maximum sum is 10^6 * 10^9 = 10^15, which exceeds int, so use long long.
    - Arrays are static (global) to avoid stack overflow.
Complexity:
    - Time: O(n * m + q).
    - Space: O(n * m + q).
*/
#include <stdio.h>
static long long A[1005][1005];
static int Q[100005][4];
int main(void)
{
    int n, m, q;
    scanf("%d %d %d", &n, &m, &q);
    
    for (int i = 1; i<n+1;i++)
    {
        for(int j = 1; j<m+1; j++)
        {
            long long x;
            scanf("%lld", &x);
            A[i][j] = A[i-1][j] + A[i][j-1] - A[i-1][j-1] + x;
        }
    }
    for (int i = 0; i<q; i++)
    {
        for (int j = 0; j<4; j++)
        {
            scanf("%d", &Q[i][j]);
        }
    }

    for (int i = 0; i<q; i++)
    {
        int a = Q[i][0], b = Q[i][1], c = Q[i][2], d = Q[i][3];
        printf("%lld\n", A[c][d] - A[a-1][d] - A[c][b-1] + A[a-1][b-1]);
    }

    return 0;
}