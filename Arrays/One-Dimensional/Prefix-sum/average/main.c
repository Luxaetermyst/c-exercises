/*
Problem:
    Given an array A of n integers, count the number of non-empty contiguous
    subarrays whose average is equal to k.
    Input
        Line 1: two integers n, k (1 <= n <= 10^5, |k| <= 10^6)
        Line 2: n integers A[i] (|A[i]| <= 10^6)
    Output
        One line: the number of subarrays with average k.
Solution:
- Mathematical transformation:
      (A[l] + ... + A[r]) / (r - l + 1) = k
      <=> (A[l] - k) + ... + (A[r] - k) = 0.
- Prefix sums (1-indexed, stored directly in array A of size n + 1, with A[0] = 0):
      A[i] = (x_1 - k) + (x_2 - k) + ... + (x_i - k).
  A subarray (l, r] has average k iff A[r] - A[l] = 0, i.e., A[r] == A[l].
- Sort the prefix sum array A in non-decreasing order using qsort.
- Count consecutive equal elements of length `mark` and add mark * (mark - 1) / 2
  to `count` (including the final group after the loop).
- Values in A can reach 2 * 10^11 and the answer can reach ~5 * 10^9, exceeding int,
  so use long long. Array A is allocated with calloc and freed at the end.
Complexity:
- Time: O(nlog(n)).
- Space: O(n).
*/
#include <stdio.h>
#include <stdlib.h>

int cmp(const void *a, const void *b)
{
    long long x = *(const long long*) a;
    long long y = *(const long long*) b;

    return (x>y) - (x<y);
}

int main(void)
{
    long long n, k;
    scanf("%lld %lld", &n, &k);
    long long *A = calloc(n+1, sizeof(long long));
    for (int i = 1; i<n+1; i++)
    {
        long long x;
        scanf("%lld", &x);
        A[i] = A[i-1] + x - k;
    }
    qsort(A, n+1, sizeof(long long), cmp);
    long long count = 0;
    long long mark = 1;
    for (int i = 1; i<n+1; i++)
    {
        if (A[i] == A[i-1])
        {
            mark++;
        }
        else
        {
            count += mark*(mark - 1)/2;
            mark = 1;
        }
    }
    count += mark * (mark - 1) / 2;
    printf("%lld", count);

    free(A);

    return 0;
}