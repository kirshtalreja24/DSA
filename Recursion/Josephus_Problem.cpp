/*
    Josephus Problem / Find the Winner of the Circular Game (LeetCode 1823)

    n friends sit in a circle, numbered 1 to n. Starting from friend 1, count k
    friends clockwise (including the starting one); the last one counted leaves
    the circle. Counting restarts from the next friend. Return the winner.

    Input:  n = 5, k = 2
    Output: 3
    (friends leave in the order 2, 4, 1, 5)
*/

#include <iostream>
using namespace std;

// 0-based recurrence: J(1) = 0, J(n) = (J(n - 1) + k) % n
int josephus(int n, int k) {
    if (n == 1) return 0;
    return (josephus(n - 1, k) + k) % n;
}

int findTheWinner(int n, int k) {
    return josephus(n, k) + 1;
}

int main() {
    cout << findTheWinner(5, 2) << endl;
    return 0;
}
