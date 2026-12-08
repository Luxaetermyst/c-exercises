/*
Problem:
    Given an array of length n consisting of integers, count the number
    of contiguous subsequences with a sum equal to x.

    Input : first line: n and x
            second line: n integers of the array
    Output: one integer, the number of subsequences that satisfy the condition
    Constraints: 1 <= n <= 10^5, -10^9 <= A_i, x <= 10^9

Solution:
    Build an array A of n + 1 pairs (val, idx), where A[0] = (0, 0) and
    A[i].val is the prefix sum of the first i elements with A[i].idx = i.
    A subarray (j, i] has sum A[i].val - A[j].val = x, meaning A[j].val =
    A[i].val - x with j < i.
    Sort A primarily by val and secondarily by idx. For each element A[i],
    binary search the range [l, r) where val equals A[i].val - x. Since idx
    within [l, r) is sorted in ascending order, binary search the first
    position idxMark with idx >= A[i].idx and add (idxMark - l) to count.

Complexity:
    Time : O(n log(n)).
    Space: O(n).
*/

#include <stdio.h>
#include <stdlib.h>
typedef struct 
{
    long long val, idx;
} Pair;


int cmp(const void *a, const void *b)
{
    const Pair x = *(Pair*)a;
    const Pair y = *(Pair*)b;
    if(x.val != y.val)
    {
        return (x.val>y.val) - (x.val<y.val);
    }
    else
    {
        return (x.idx>y.idx) - (x.idx < y.idx);
    }
    
}

int lower_bound_val(Pair *A, long long left, long long right, long long x)
{
    while (left < right)
    {
        long long mid = left + (right - left)/2;
        if(x <= A[mid].val)
        {
            right = mid;
        }
        else
        {
            left = mid+1;
        }
    }
    return left;
}
int lower_bound_idx(Pair *A, long long left, long long right, long long x)
{
    while (left < right)
    {
        long long mid = left + (right - left)/2;
        if(x <= A[mid].idx)
        {
            right = mid;
        }
        else
        {
            left = mid+1;
        }
    }
    return left;
}

int main(void)
{
    long long n, x;
    scanf("%lld %lld", &n, &x);
    Pair *A = malloc((n+1) * sizeof(Pair));
    A[0].val = 0;
    A[0].idx = 0;
    for (int i = 1; i<n+1; i++)
    {
        long long v;
        scanf("%lld", &v);
        A[i].val = A[i-1].val + v;
        A[i].idx = i;
    }
    qsort(A, n+1, sizeof(Pair), cmp);
    long long count = 0;
    for (int i = 0; i<n+1; i++)
    {
        long long l = lower_bound_val(A, 0, n+1, A[i].val - x);
        long long r = lower_bound_val(A, 0, n+1, A[i].val - x + 1);

        long long idxMark = lower_bound_idx(A, l, r, A[i].idx);

        count += idxMark - l;
    }

    printf("%lld", count);


    free(A);
    return 0;
}