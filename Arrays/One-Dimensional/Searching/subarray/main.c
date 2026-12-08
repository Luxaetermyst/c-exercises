/*
Problem:
    Given an array a of n integers and an integer S, find the longest
    contiguous subarray of a whose sum does not exceed S.

    Input : first line: n and S
            second line: n integers a_i
    Output: one integer, the length of the longest valid subarray,
            or -1 if no such subarray exists
    Constraints: 1 <= n <= 2 * 10^5, 0 <= |a_i|, |S| <= 10^9

Solution:
    Let P[i] be the prefix sum of the first i elements (P[0] = 0).
    The subarray (l, r] has sum P[r] - P[l], so the condition becomes
    P[l] >= P[r] - S, and we want to maximize r - l with l < r.
    Since a_i can be negative, P is not monotonic, so sort the pairs 
    (P[i], i) by value. For each r, binary search the first position pos
    with P >= P[r] - S; every pair from pos to the end is valid.
    Among them take the smallest original index l using a suffix minimum
    array sufMin[pos], then update the answer with r - l if l < r.

Complexity:
    Time : O(n log(n)).
    Space: O(n).
*/
#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    long long val;
    int idx;
} Pair;

int cmp(const void *a, const void *b)
{
    const Pair *x = (Pair*) a;
    const Pair *y = (Pair*) b;

    if (x->val != y->val)
    {
        return (x->val > y->val) - (x->val < y->val);
    }
    else
    {
        return (x->idx > y->idx) - (x->idx < y->idx);
    }
}

int lower_bound(Pair *A, int left, int right, long long x)
{
    while(left<right)
    {
        int mid = left + (right - left)/2;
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




int main(void)
{
    int n;
    scanf ("%d", &n);
    long long S;
    scanf ("%lld", &S);

    long long *P = malloc((n+1)*sizeof(long long));
    Pair *sortedP = malloc((n+1)*sizeof(Pair)); 
    int *sufMin = malloc((n+2)*sizeof(int));
    P[0] = 0;
    for (int i = 1; i < n+1; i++)
    {
        long long x;
        scanf("%lld", &x);
        P[i]= P[i-1] + x;
    }
    for (int i = 0; i<n+1; i++)
    {
        sortedP[i].val = P[i];
        sortedP[i].idx = i;
    }
    qsort(sortedP, n+1, sizeof(Pair), cmp);

    sufMin[n+1] = n + 1;
    for (int i = n; i >= 0; i--)
    {
        if(sortedP[i].idx < sufMin[i+1])
        {
            sufMin[i] = sortedP[i].idx;
        }
        else
        {
            sufMin[i] = sufMin[i+1];
        }
    }

    int maxLength = -1;
    for (int r = 1; r<=n; r++)
    {
        int mark = lower_bound(sortedP, 0, n+1, P[r] - S);
        int l = sufMin[mark];
        if(r > l && r-l > maxLength)
        {
            maxLength = r-l;
        }
    }
    printf("%d\n", maxLength);

    free(P);
    free(sortedP);
    free(sufMin);


    return 0;
}