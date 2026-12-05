/*
Problem:
    A Hamming number is a positive integer whose only prime factors are 2, 3, 5.
    Given q queries, each an integer m, list all Hamming numbers in ascending
    order and print the position of m in that list (1-indexed), or -1 if m is
    not a Hamming number.

    Input : first line: q
            next q lines: one integer m per line
    Output: q lines, the answer for each query
    Constraints: 1 <= q <= 10^5, 1 <= m <= 10^18

Solution:
    Every Hamming number is 2^a * 3^b * 5^c, and by unique factorization each
    triple (a, b, c) gives a different number, so there are no duplicates.
    Since m <= 10^18, we only need Hamming numbers up to 10^18. There are only
    about 10^4 of them, so we can generate all of them once:
        p2     runs over 2^a             while p2 <= 10^18
        p2_3   starts at p2, times 3     while p2_3 <= 10^18
        p2_3_5 starts at p2_3, times 5   while p2_3_5 <= 10^18
    The innermost value is 2^a * 3^b * 5^c, so we push it into the list.
    No overflow: a value is multiplied only after passing the <= 10^18 check,
    so the largest value reached is 5 * 10^18 < 9.2 * 10^18 (limit of long long).
    After sorting the list, each query is a binary search:
        found at index mid -> answer is mid + 1 (the list is 1-indexed)
        not found          -> answer is -1

Complexity:
    Let K ~ 10^4 be the number of Hamming numbers up to 10^18.
    Time : O(K log K + q log K) for generating, sorting and answering queries.
    Space: O(K + q).
*/

#include <stdio.h>
#include <stdlib.h>
int cmp(const void *a, const void *b)
{
    long long x = *(long long*)a;
    long long y = *(long long*)b;
    return (x>y) - (x<y);
}

int main(void)
{
    int q;
    scanf("%d",&q);
    long long *M = malloc(q * sizeof(long long));
    for (int i = 0; i<q; i++)
    {
        scanf("%lld", &M[i]);
    }

    long long *hamming = malloc(sizeof(long long));
    int idx = 0;
    long long NUM = 1;

    for (int i = 0; i<18; i++)
    {
        NUM *= 10;
    }
    for (long long p2 = 1; p2 <= NUM; p2*=2)
    {
        for(long long p2_3 = p2; p2_3 <= NUM; p2_3 *= 3 )
        {
            for(long long p2_3_5 = p2_3; p2_3_5 <= NUM; p2_3_5 *=5 )
            {
                hamming[idx] = p2_3_5;
                idx++;
                hamming = (long long*) realloc(hamming, (idx+1)*sizeof(long long));
            }
        }
    }
    qsort(hamming, idx, sizeof(long long), cmp);

    for(int i = 0; i<q; i++)
    {
        int ans = -1;
        int left = 0;
        int right = idx-1;
        while (left <= right)
        {
            int mid = left + (right - left)/2;
            if(M[i] == hamming[mid])
            {
                ans = mid+1;
                break;
            }
            else if (M[i] > hamming[mid])
            {
                left = mid + 1;
            }
            else
            {
                right = mid - 1;
            }
        }
        printf("%d\n", ans);
    }
    free(M);
    free(hamming);

    return 0;
}