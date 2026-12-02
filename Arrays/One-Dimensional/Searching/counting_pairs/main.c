/*
Problem:
    Given an array A of n positive integers, count the pairs (i, j) with i < j
    such that l <= A[i] + A[j] <= r.

    Input : first line: n, l, r
            second line: n integers A[i]
    Output: one integer, the number of valid pairs
    Constraints: 1 <= n <= 10^5, 1 <= A[i], l, r <= 10^9

Solution:
    The condition only depends on the sum of two values, not on their positions,
    so we can sort A freely. After sorting, for each i we only look at j in (i, n),
    which guarantees i < j and counts every pair exactly once.
    For a fixed i we need l - A[i] <= A[j] <= r - A[i]. Those A[j] are contiguous,
    so two calls of search_left give:
        left  = first position in [i+1, n) with A[j] >= l - A[i]
        right = first position in [i+1, n) with A[j] >= r - A[i] + 1
                (the first position where the sum is already greater than r)
    The number of valid j for this i is right - left.

Complexity:
    Time : O(n log n).
    Space: O(n).
*/

#include <stdio.h>
#include <stdlib.h>

int search_left(int left, int right, int n, int A[n], int x)
{

    int mid = left + (right - left)/2;
    while (left<right)
    {
        if (x <= A[mid])
        {
            right = mid;
        }
        else
        {
            left = mid + 1;
        }
        mid = left + (right - left)/2;
    }
    return mid;
}

int cmp (const void *a, const void *b)
{
    int x = *(int*) a;
    int y = *(int*) b;
    return (x>y) - (x<y);
}
int main(void)
{
    int n, l, r;
    scanf("%d %d %d", &n, &l, &r);
    int A[n];
    for (int i = 0; i<n; i++)
    {
        scanf("%d", &A[i]);
    }
    qsort(A, n, sizeof(A[0]), cmp);
    long long count = 0;
    for (int i = 0; i< n; i++)
    {

        int left = search_left(i+1, n, n, A, l - A[i]);
        int right = search_left(i+1, n, n, A, r - A[i]+1);
        
        count += right - left;

    }

    printf ("%lld\n", count);

    return 0;
}