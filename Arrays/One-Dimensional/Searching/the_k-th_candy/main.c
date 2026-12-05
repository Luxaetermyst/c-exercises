/*
Problem:
    There are n candy types. Type i has a[i] candies, each weighing w[i]
    (all w[i] are distinct). Line up all candies in non-decreasing order of weight.
    For each of q queries k, output the weight of the k-th candy in the line.

    Input : first line: n, q
            next n lines: a[i], w[i]
            next q lines: one integer k per line
    Output: q lines, the answer of each query
    Constraints: 1 <= n, q <= 10^5, 1 <= a[i], w[i] <= 10^9,
                 1 <= k <= a[1] + ... + a[n] <= 10^14

Solution:
    Sort the candy types by weight, then build prefix sums of the counts:
    sum[i] = a[0] + ... + a[i]. Type i occupies positions (sum[i-1], sum[i]].
    For each query k, binary search the first i with sum[i] >= k;
Complexity:
    Time : O((n + q) log n).
    Space: O(n + q).
*/

#include <stdio.h>
#include <stdlib.h>

typedef struct 
{
    int quantity, weight;
} Pair;

int cmp (const void *a, const void *b)
{
    const Pair *x = a;
    const Pair *y = b;
    return x->weight - y->weight;
}



int main(void)
{
    int n, q;
    scanf("%d %d", &n, &q);

    Pair *A = malloc(n * sizeof(Pair));
    for (int i = 0; i < n; i++) 
    {
        scanf("%d %d", &A[i].quantity, &A[i].weight);
    }

    qsort(A, n, sizeof(A[0]), cmp);

    long long *sum = malloc(n * sizeof(long long));
    sum[0] = A[0].quantity;
    for (int i = 1; i < n; i++)
    {
        sum[i] = sum[i-1] + A[i].quantity;
    }
    int Q[q];
    for(int i = 0; i < q; i++) 
    {
        long long k;
        scanf("%lld", &k);
        int left = 0, right = n;
        while(left<right)
        {
            int mid = left + (right-left)/2;
            if(k <= sum[mid])
            {
                right = mid;
            } 
            else
            {
                left = mid + 1;
            }
        }
        Q[i] = left;
    }
    for (int i = 0; i < q; i++)
    {
        printf ("%d\n", A[Q[i]].weight);

    }
    free(A);
    free(sum);
    return 0;
}