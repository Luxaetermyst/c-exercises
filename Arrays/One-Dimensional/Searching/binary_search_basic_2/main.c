/*
Problem:
    Given a non-decreasing array A of n integers. There are q queries,
    each query is an integer x. Find the smallest index i such that A[i] = x.
    Input
        Line 1: two integers n, q
        Line 2: n space-separated integers A[i] in non-decreasing order
        q following lines: each line contains an integer x, a query
    Output
        For each query, one line: the smallest index i such that A[i] = x,
        or -1 if x cannot be found.
Complexity:
    - Time: O(n + q log n).
    - Space: O(n + q).
*/

#include <stdio.h>

int check(long long n, long long A[n], long long x) {
    long long left = 0, right = n;   
    while (left < right) {
        long long mid = left + (right - left) / 2;
        if ( x <= A[mid]) {
            right = mid;
        } else {
            left = mid + 1;
        }
    }
    if (left < n && A[left] == x) {
        return left + 1;
    } else {
        return -1;
    }

}
int main(){
    long long n, q;
    scanf("%lld %lld", &n, &q);
    long long A[n], Q[q];
    for (long long i = 0; i<n; i++) {
        scanf("%lld", &A[i]);
    }
    for(long long i = 0; i<q; i++){
        scanf("%lld", &Q[i]);
    }
    for (long long i = 0; i<q; i++) {
        printf ("%d\n", check(n, A, Q[i]));
    }
    return 0;
}
