/*
Problem:
    You are given an array A of n integers.
    Find the minimum number of numbers you need to replace to make A consist
    of only consecutive integers.

    Input : first line: an integer n
            second line: n integers A[i]
    Output: print the minimum number of integers you have to replace
    Constraints: 1 <= n <= 10^5, 1 <= A[i] <= 10^9

Solution:
    The final array is n distinct values a, a+1, ..., a+n-1. Sort A and remove
    duplicates into B (u distinct values), since only one copy of each value
    can be kept. Try each B[i] as the start of the window [B[i], B[i] + n - 1]:
    high_bound (binary search) finds the last k with B[k] <= B[i] + n - 1, so
    k - i + 1 elements stay and n - 1 - (k - i) must be replaced.
    The answer is the minimum over all i.

Complexity:
    Time : O(n log n).
    Space: O(n).
*/

#include <stdio.h>
#include <stdlib.h>

int cmp (const void *a, const void *b)
{
    int x = *(int*)a;
    int y = *(int*)b;
    return (x>y) - (x<y);
}

int high_bound(int left, int right, int n, int A[n], int x)
{
    while(left < right)
    {
        int mid = left + (right-left)/2 + 1;
        if(x >= A[mid])
        {
            left = mid;
        }
        else
        {
            right = mid - 1;
        }
    }
    return left;
}

int main(void)
{
    int n;
    scanf("%d", &n);
    int *A = malloc(n * sizeof(int));
    int *B = malloc(n * sizeof(int));
    for (int i = 0; i<n; i++)
    {
        scanf("%d", &A[i]);
    }
    qsort(A, n, sizeof(int), cmp);

    int u = 0;
    int count = n;
    
    for (int i = 0; i<n; i++)
    {
        if(i == 0 || A[i-1]!=A[i])
        {
            B[u] = A[i];
            u++;
        }
    }

    for (int i = 0; i < u; i++)
    {
        int k = high_bound(i, u-1, u, B, B[i] + n-1);
        int m = n - 1 - (k - i);
        if (count > m)
        {
            count = m;
        }
    }

    printf("%d\n", count);
    free(A);
    free(B);
    return 0;
}