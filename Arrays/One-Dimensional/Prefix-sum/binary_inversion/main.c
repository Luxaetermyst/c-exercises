/*
Problem:
    Given a binary string S of length n and q queries [l, r].
    For each query, count the pairs of positions (i, j) such that
    l <= i < j <= r, S[i] = 1, S[j] = 0.
    Input
        Line 1: two integers n, q (1 <= n, q <= 2 * 10^5)
        Line 2: the binary string S of length n (only characters 0 and 1)
        q following lines: each line contains two integers l, r (1 <= l <= r <= n)
    Output
        q lines: the i-th line is the number of pairs for query i.
Solution:
    - Prefix arrays (1-indexed):
      pref1[i] = number of '1' in S[1..i],
      pref0[i] = number of '0' in S[1..i],
      inv[i]   = number of pairs (x, y) with x < y <= i, S[x] = 1, S[y] = 0.
    - Build: when S[i] = '0', it pairs with every '1' before it, so
      inv[i] = inv[i-1] + pref1[i-1]; otherwise inv[i] = inv[i-1].
    - Query (l, r): inv[r] - inv[l-1] counts every pair whose '0' lies in [l, r],
      including pairs whose '1' is before l. Each '0' in [l, r] pairs with all
      pref1[l-1] ones before l, so subtract them:
      answer = inv[r] - inv[l-1] - pref1[l-1] * (pref0[r] - pref0[l-1]).
    - The answer can reach about (n/2)^2 = 10^10, which exceeds int, so use long long.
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

    char *str = malloc((n+1)*sizeof(char));
    scanf("%s", str);
    
    long long *pref0 = calloc(n+1, sizeof(long long));
    long long *pref1 = calloc(n+1, sizeof(long long));
    long long *inv = calloc(n+1, sizeof(long long));

    for (int i = 1; i<n+1; i++)
    {
        pref0[i] = pref0[i-1];
        pref1[i] = pref1[i-1];
        inv[i] = inv[i-1];
        if(str[i-1] == '1')
        {
            pref1[i]++;   
        }
        else
        {
            pref0[i]++;
            inv[i] += pref1[i-1];
        }
    }

    int (*Q)[2] = malloc(q*sizeof(*Q));
    for(int i = 0; i<q; i++)
    {
        scanf("%d %d", &Q[i][0], &Q[i][1]);
    }

    for(int i = 0; i<q; i++)
    {
        int l = Q[i][0];
        int r = Q[i][1];
        long long count = inv[r] - inv[l-1] - pref1[l-1]*(pref0[r] - pref0[l-1]);
        printf("%lld\n", count);
    }

    free(pref0);
    free(pref1);
    free(inv);
    free(str);
    free(Q);

    return 0;
}