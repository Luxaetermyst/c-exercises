/*
Problem:
    Given a sorted array A of n distinct integers in ascending order. There are q queries,
    each query is an integer x. Determine the position of x in the array A.
    Input
        Line 1: two integers n, q (1 <= n, q <= 10^5)
        Line 2: n integers A[i] in ascending order (1 <= A[i] <= 10^9)
        q following lines: each line contains an integer x (1 <= x <= 10^9), a query
    Output
        For each query, one line: the position of x in A (a valid answer always exists).
Solution:
    - Binary search on the sorted array, one search per query.
Complexity:
    - Time: O(n + q log n).
    - Space: O(n + q).
*/
#include <stdio.h>
int search(int a[], int n, int query) {
    int l = 0, h = n-1;
    int idx = (l+h)/2, searchNumber = a[idx];
    while (query != searchNumber) {
        if (query > searchNumber) {
            l = idx + 1;
            idx = (l+h)/2;
            searchNumber = a[idx];
        } else {
            h = idx - 1;
            idx = (l+h)/2; 
            searchNumber = a[idx];      
        }
    }
    return idx;
}
int main() {
    int n, q;
    scanf("%d", &n);
    scanf("%d", &q);
    int a[n], query[q];
    for (int i = 0; i<n; i++) {
        scanf("%d", &a[i]);
    }
    for (int i = 0; i<q; i++) {
        scanf("%d", &query[i]);
    }
    for (int i = 0; i<q; i++) {
        printf("%d\n", search(a, n, query[i]) + 1);
    }
    
    return 0;
}