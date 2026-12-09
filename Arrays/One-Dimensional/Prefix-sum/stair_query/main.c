/*
Problem:
    Given an array A of n integers. Let f(l, r) = 1 * A[l] + 2 * A[l+1] + ... + (r-l+1) * A[r].
    Given q queries of the form (l, r), find f(l, r).
    Input
        Line 1: two integers n, q (1 <= n, q <= 10^5)
        Line 2: n integers A[i] (|A[i]| <= 10^6)
        q following lines: each line contains two integers l, r (1 <= l <= r <= n)
    Output
        q lines: the i-th line is f(l, r) for query i.
Solution:
    - Suffix sums (1-indexed, A[i] is A[i-1] in the code, index n+1 is 0):
      suffSumA[i]    = A[i] + A[i+1] + ... + A[n],
      suffSumSumA[i] = suffSumA[i] + suffSumA[i+1] + ... + suffSumA[n].
    - Idea: A[k] has weight (k-l+1) in f(l, r), which equals the number of
      indices j in [l, k]. So f(l, r) = sum over j in [l, r] of (A[j] + ... + A[r]).
    - A[j] + ... + A[r] = suffSumA[j] - suffSumA[r+1], therefore:
      f(l, r) = (suffSumA[l] + ... + suffSumA[r]) - (r-l+1) * suffSumA[r+1]
              = suffSumSumA[l] - suffSumSumA[r+1] - (r-l+1) * suffSumA[r+1].
    - The answer can reach about 10^6 * 10^5 * 10^5 / 2 = 5 * 10^15, which
      exceeds int, so use long long.
    - Q is stored as long long (*Q)[2] allocated with malloc; all arrays are freed at the end.
Complexity:
    - Time: O(n + q).
    - Space: O(n + q).
*/
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int n, q;
    scanf("%d %d", &n, &q);
    long long *A = malloc(n*sizeof(long long));
    long long *suffSumA = calloc(n+2, sizeof(long long));
    long long *suffSumSumA = calloc(n+2, sizeof(long long));

    for (int i = 0; i<n; i++)
    {
        scanf("%lld", &A[i]);
    }
    for (int i = n; i > 0; i--)
    {

        suffSumA[i] = suffSumA[i+1] + A[i-1];
        suffSumSumA[i] = suffSumSumA[i+1] + suffSumA[i];
    }

    long long (*Q)[2] = malloc(q*sizeof(*Q));
    for (int i = 0; i<q; i++)
    {
        scanf("%lld %lld", &Q[i][0], &Q[i][1]);
    }
    for (int i = 0; i<q; i++)
    {
        int l = Q[i][0];
        int r = Q[i][1];
        long long ans = suffSumSumA[l] - suffSumSumA[r+1] - (r-l+1) * (suffSumA[r+1]);
        printf("%lld\n", ans);
    }
    free(Q);
    free(suffSumA);
    free(suffSumSumA);
    free(A);
    return 0;
}