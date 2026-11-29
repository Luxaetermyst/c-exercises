/*
Problem:
    Given an array A of n positive integers.
    Calculate the number of subarrays with sum larger than or equal to k.
    Input:
    - The first line contains 2 integers n, k.
    - The second line contains n space-separated integers A_i.
    Output:
    - Print an integer: the number of subarrays with sum >= k.
Solution:
    Two pointers. All A[i] > 0, so a longer window has a larger sum.
    - For each left end i, find the smallest mark such that A[i..mark-1] has sum >= k.
    mark never moves back as i grows.
    - Every subarray starting at i and ending at mark-1..n-1 is valid, so add n - mark + 1.
    - If mark reaches n and sum < k, add nothing.
Complexity:
    - Time:  O(n)
    - Space: O(n)
*/
#include <stdio.h>

int main(){
    int n,k,A[100005],mark = 0, sum = 0, num = 0;
    scanf("%d", &n);
    scanf("%d", &k);
    for (int i = 0; i<n; i++) {
        scanf("%d", &A[i]);
    }
    for (int i = 0; i<n; i++) {
        
        while(sum < k && mark < n) {
            sum += A[mark];
            mark++;
        }
        if (sum >= k) {
            num += n - mark + 1;
        }
        sum -= A[i];
    }
    printf("%d",num);
    return 0;
}
