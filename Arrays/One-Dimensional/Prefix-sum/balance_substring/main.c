/*
Problem:
    Given a binary string S, count the number of non-empty substrings
    where the number of 0 is equal to the number of 1.

    Input : the first line contains the string S
    Output: one integer, the number of satisfied substrings
    Constraints: 1 <= |S| <= 10^5

Solution:
    Map '1' to +1 and '0' to -1, and let A[i] be the prefix sum of the
    first i characters (A[0] = 0).
    The substring (l, r] has sum A[r] - A[l], and it is balanced exactly
    when A[l] == A[r], so we count pairs l < r with equal prefix values.
    A[i] lies in [-n, n], so shift it by n and use count[A[i] + n] to
    store how many times each value appears (A[0] included).
    A value that appears c times forms c * (c - 1) / 2 pairs, so the
    answer is the sum of this over all values.

Complexity:
    Time : O(n).
    Space: O(n).
*/
#include <stdio.h>
#include <string.h>

int main(void)
{
    char S[100005];
    int count[200005];
    scanf("%s", S);

    int s = strlen(S);
    int A[s+1];
    A[0] = 0;

    for (int i = 0; i<=2*s;i++)
    {
        count[i] = 0;
    }
    count[A[0] + s]++;
    for (int i = 1; i<s+1; i++)
    {
        if (S[i-1] == '1')
        {
            A[i] = A[i-1] + 1;
        }
        else
        {
            A[i] = A[i-1] - 1;
        }
        count[A[i] + s]++;
    }
    long long ans = 0;
    for (int i = 0; i<=2*s; i++)
    {
        long long c = count[i];
        ans += c*(c-1)/2;
    }

    printf("%lld", ans);

    return 0;
}