/*
Problem:
    Given an array of n integers consisting of only {-1, 0, 1}, choose an
    index i in [1, n] to maximize the larger of the two expressions:
        1) -(a_1 + a_2 + ... + a_i) + (a_{i+1} + ... + a_n)
        2)  (a_1 + a_2 + ... + a_i) - (a_{i+1} + ... + a_n)

    Input : first line: an integer n
            second line: n integers of the array
    Output: one integer, the maximum possible score
    Constraints: 1 <= n <= 10^5, a_i in {-1, 0, 1}

Solution:
    Build a prefix sum array A of size n + 1 where A[0] = 0, A[i] is the sum
    of the first i elements, and sum holds the total sum of all n elements.
    For a chosen index i (1 <= i <= n), the suffix sum from i + 1 to n is
    sum - A[i]. Substituting this into the two expressions yields:
        -A[i] + (sum - A[i]) = sum - 2 * A[i]
         A[i] - (sum - A[i]) = 2 * A[i] - sum
    Thus, the larger value at index i is |sum - 2 * A[i]|.
    Iterate i from 1 to n, compute a = sum - 2 * A[i], and update max with |a|.

Complexity:
    Time : O(n).
    Space: O(n).
*/
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int n;
    scanf("%d", &n);
    int *A = malloc((n+1)*sizeof(int));
    A[0] = 0;
    int sum = 0;
    for (int i = 1; i<n+1; i++)
    {
        int x;
        scanf("%d", &x);
        A[i] = A[i-1] + x;
        sum += x;
    }
    int max = -1000000;
    for (int i = 1; i<=n; i++)
    {
        int a = sum - 2 * A[i];
        if (a>=0)
        {
            if (a>=max)
            {
                max = a;
            }
        }
        else
        {
            if (-a>=max)
            {
                max = -a;
            }
        }
        
    }

    printf("%d", max);

    free(A);
    return 0;
}