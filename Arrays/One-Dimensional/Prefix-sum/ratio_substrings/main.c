/*
Problem:
    Given a binary string of length n and two integers x, y.
    Count the contiguous substrings where the ratio between the number of 0s
    and the number of 1s is x / y.
    Input
        Line 1: two integers x, y
        Line 2: a binary string of length n (1 <= x, y <= n <= 10^5)
    Output
        One integer: the number of valid substrings.
Solution:
    - c0 / c1 = x / y  <=>  c1 * x - c0 * y = 0, so give '1' the weight +x
      and '0' the weight -y. A substring is valid iff its total weight is 0.
    - Build prefix sums P. Substring (l, r] is valid iff P[l] == P[r].
    - So the answer is the number of pairs i < j with P[i] == P[j]:
      sort P, then each group of k equal values adds k * (k - 1) / 2.
    - Use long long (P up to 10^10, answer up to about 5 * 10^9).
Complexity:
    - Time: O(nlog(n)).
    - Space: O(n).
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int cmp(const void *a, const void *b)
{
    long long x = *(const long long*)a;
    long long y = *(const long long*)b;
    return (x>y) - (y>x);
}

int main(void)
{
    long long x,y;
    char str[100005];
    scanf("%lld %lld %s", &x, &y, str);
    int n = strlen(str);

    long long *P = calloc(n+1, sizeof(long long));
    for (int i = 1; i<n+1; i++)
    {
        if (str[i-1] == '1')
        {
            P[i] = P[i-1] + x;
        }
        else
        {
            P[i] = P[i-1] - y;
        }
    }

    qsort(P, n+1, sizeof(long long), cmp);
    long long count = 0;
    long long mark = 1;
    for(int i = 1; i<n+1; i++)
    {
        if (P[i] == P[i-1])
        {
            mark ++;
        }
        else
        {
            count += mark*(mark-1)/2;
            mark = 1;
        }
    }
    count += mark*(mark-1)/2;

    printf("%lld", count);
    free(P);
    return 0;
}