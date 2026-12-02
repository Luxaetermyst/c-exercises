/*
    Problem:
    Given an array A of n positive integers and q queries (l, r, x),
    count the occurrences of x in the subarray A[l..r].

    Input : first line: n, q
            second line: n integers A[i]
            next q lines: l r x
    Output: q lines, the i-th line is the answer to query i

Solution:

    Store each element as a pair (val, idx), where idx is the original position (0-based).
    Sort by val first, then by idx. Elements equal to x are now contiguous,
    and their idx values are increasing inside that block.
    Each query uses 4 binary searches:
        1) search_left_val  : first position of x in the sorted array
        2) search_right_val : last position of x in the sorted array
        3) search_left_idx  : inside that block, first element with idx >= l-1
        4) search_right_idx : inside that block, last element with idx <= r-1
    Answer = (result 4) - (result 3) + 1, or 0 if no element qualifies.

Complexity:
    Time: O((n + q) log n).
    Space: O(n + q).
*/

#include <stdio.h>
#include <stdlib.h>

typedef struct 
{
    int idx, val;
} Pair;

int search_left_val(int l, int r, int n, Pair A[n], int x)
{
    int left = l;
    int right = r;
    int mid = left + (right - left)/ 2;
    while(left<right)
    {
        if (x <= A[mid].val) 
        {
            right = mid;
        }
        else
        {
            left = mid + 1;
        }
        mid = left + (right - left)/ 2;
    }
    if (x==A[mid].val)
    {
        return mid;
    } 
    else
    {
        return -1;
    }

}

int search_right_val(int l, int r, int n, Pair A[n], int x)
{
    int left = l;
    int right = r;
    int mid = left + (right - left + 1)/ 2;
    while(left<right)
    {
        if (x >= A[mid].val) 
        {
            left = mid;
        }
        else
        {
            right = mid - 1;
        }
        mid = left + (right - left + 1)/ 2;
    }
    if (x==A[mid].val)
    {
        return mid;
    } 
    else
    {
        return -1;
    }
}
int search_left_idx(int l, int r, int n, Pair A[n], int x)
{
    if (A[r].idx < x)
    {
        return -1;
    }
    int left = l;
    int right = r;
    int mid = left + (right - left)/ 2;
    while(left<right)
    {
        if (x <= A[mid].idx) 
        {
            right = mid;
        }
        else
        {
            left = mid + 1;
        }
        mid = left + (right - left)/ 2;
    }
    return left;

}

int search_right_idx(int l, int r, int n, Pair A[n], int x)
{
    if (A[l].idx > x)
    {
        return -1;
    }
    int left = l;
    int right = r;
    int mid = left + (right - left + 1)/ 2;
    while(left<right)
    {
        if (x >= A[mid].idx) 
        {
            left = mid;
        }
        else
        {
            right = mid - 1;
        }
        mid = left + (right - left + 1)/ 2;
    }
    return right;

}

int count(int l, int r, int x, int n, Pair A[n])
{
    int left = search_left_val (0, n-1, n, A, x);
    if (left == -1) 
    {
        return 0;
    }
    else
    {
        int right = search_right_val (0, n-1, n, A, x);
        int left_idx = search_left_idx (left, right, n, A, l-1);
        int right_idx = search_right_idx (left, right, n, A, r-1);
        if (left_idx == -1|| right_idx == -1||left_idx > right_idx)
        {
            return 0;
        }
        else
        {
            return right_idx - left_idx + 1;
        }
    }

    
}

int cmp(const void *a, const void *b)
{
    const Pair *x = a;
    const Pair *y = b;
    if(x->val == y->val)
    {
        return x->idx - y->idx;
    } 
    else
    {
        return x->val - y->val;
    }
}

int main(void)
{
    int n, q;
    scanf("%d %d", &n, &q);
    Pair A[n];
    for (int i = 0; i<n; i++) 
    {
        scanf("%d", &A[i].val);
        A[i].idx = i;
    }
    qsort (A, n, sizeof(A[0]), cmp);
    int Q[q][3];
    for(int i = 0; i < q; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            scanf("%d", &Q[i][j]);
        }
    }
    for(int i = 0; i<q; i++)
    {
        printf("%d\n", count(Q[i][0], Q[i][1], Q[i][2], n, A));
    }
    return 0;
}