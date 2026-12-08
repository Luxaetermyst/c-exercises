/*
Problem:
    The Gnimmah distance of two strings of equal length is the number of
    positions where the corresponding characters are equal.
    Given strings A and B with |A| > |B|, compute the sum of the Gnimmah
    distances between B and every substring of length |B| of A.

    Input : first line: string A
            second line: string B
    Output: one integer, the sum of the distances
    Constraints: 1 <= |A|, |B| <= 10^5, lowercase English letters only

Solution:
    Count the contribution of each B[i]. It is compared with A[p] for every
    p in [i, i + lenA - lenB], so the answer is the number of pairs (i, p)
    with A[p] == B[i] in that range.
    Sort the pairs (val, idx) of A. For each i, binary search the block of
    val == B[i], then binary search idx in [i, i + lenA - lenB] inside it.

Complexity:
    Time : O((n + m)log(n)).
    Space: O(n).
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct 
{
    char val;
    int idx;
} Pair;

int cmp(const void* a, const void* b)
{
    const Pair *x = (Pair*)a;
    const Pair *y = (Pair*)b;

    if(x->val != y->val)
    {
        return x->val - y->val;
    }
    else
    {
        return x->idx - y->idx;
    }
}
int low_bound_val(int left, int right, int n, Pair A[n], char x)
{
    while (left < right)
    {
        int mid = left + (right - left) / 2;
        if (x <= A[mid].val)
        {
            right = mid;
        }
        else
        {
            left = mid + 1;
        }
    }
    return left;
}
int low_bound_idx(int left, int right, int n, Pair A[n], int x)
{
    while (left < right)
    {
        int mid = left + (right - left) / 2;
        if (x <= A[mid].idx)
        {
            right = mid;
        }
        else
        {
            left = mid + 1;
        }
    }
    return left;
}
int main(void)
{
    Pair A[100001];
    char A_input[100001];
    char B[100001];
    scanf("%s", A_input);
    int lenA = strlen(A_input);
    for (int i = 0; i < lenA; i++)
    {
        A[i].val = A_input[i];
        A[i].idx = i;
    }
    scanf("%s", B);
    int lenB = strlen(B);
    qsort(A, lenA, sizeof(Pair), cmp);
    long long count = 0;
    for (int i = 0; i < lenB; i++)
    {
        int l = low_bound_val(0, lenA, lenA, A, B[i]);
        int r = low_bound_val(0, lenA, lenA, A, B[i] + 1);
        count += low_bound_idx(l, r, lenA, A, i + lenA - lenB + 1) - low_bound_idx(l, r, lenA, A, i);
    }
    printf("%lld", count);
    return 0;
}
