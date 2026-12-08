/*
Problem:
    Given an array A of n integers and q queries (l, r), for each query
    calculate the sum A_l + A_{l+1} + ... + A_r (1-indexed).

    Input : first line: n and q
            second line: n integers A_i
            next q lines: two integers l and r, a query
    Output: q lines, the answer of each query
    Constraints: 1 <= n, q <= 10^5, 1 <= A_i <= 10^9

Solution:
    Let P[i] be the prefix sum of the first i elements (P[0] = 0).
    The answer of query (l, r) is P[r] - P[l - 1].
    Use long long since the sum can reach 10^14.

Complexity:
    Time : O(n + q).
    Space: O(n).
*/

#include <stdio.h>
#include <stdlib.h>

typedef struct 
{
    int l, r;
} Pair;

int main(void)
{
    int n, q;
    scanf("%d %d", &n, &q);
    long long *A = malloc((n+1)*sizeof(long long));
    A[0] = 0;
    for (int i = 1; i<n+1; i++)
    {
        scanf("%lld", &A[i]);
        A[i] += A[i-1];
    }
    Pair *Q = malloc(q*sizeof(Pair));
    for (int i = 0; i<q; i++)
    {
        scanf("%d %d", &Q[i].l, &Q[i].r);
    }
    for (int i = 0; i<q; i++)
    {
        printf("%lld\n", A[Q[i].r] - A[Q[i].l-1]);
    }
    free(A);
    free(Q);
    return 0;
}