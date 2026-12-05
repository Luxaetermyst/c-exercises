/*
Problem:
    Given an array A of n integers. Count the number of sets (i, j, k) with
    i < j < k such that edges of length A[i], A[j], A[k] can form a triangle.
    Input : first line: n
            second line: n integers A[i]
    Output: the number of sets (i, j, k) which can form a triangle
    Constraints: 1 <= n <= 1500, 1 <= A[i] <= 10^9

Solution:
    Sort A in non-decreasing order. The order of i, j, k in the original array
    does not matter for the triangle condition, so we count triples of indices
    i < j < k in the sorted array. Since A[i] <= A[j] <= A[k], only the
    condition A[i] + A[j] > A[k] needs checking; the other two always hold.
    For each pair (i, j), binary search the first position r in [j+1, n) with
    A[r] >= A[i] + A[j]. Every k in [j+1, r) is valid, so add r - (j+1).
    Use long long for A[i] + A[j] and for the answer.
Complexity:
    Time : O(n^2 log n).
    Space: O(n).
*/


#include <stdio.h>
#include <stdlib.h>

int low_bound(int left, int right, int n, int A[n], long long x)
{
    while (left < right)
    {
        int mid = left + (right - left)/2;
        if (x <= A[mid])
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

int cmp(const void *a, const void *b)
{
    int x = *(int*)a;
    int y = *(int*)b;
    return (x>y) - (x<y);
}
int main(void)
{
    int n;
    scanf("%d", &n);
    int A[n];
    for(int i = 0; i<n; i++)
    {
        scanf("%d", &A[i]);
    }
    qsort(A, n, sizeof(int), cmp);

    long long count = 0;

    for(int i = 0; i<n; i++)
    {
        for(int j = i+1; j < n; j++)
        {
            int r = low_bound(j+1, n, n, A,(long long) A[i] + A[j]);
            count += r - (j+1);
        }
    }
    printf("%lld\n", count);

    return 0;
}