/*
    Egg Dropping Puzzle (LeetCode 887, Super Egg Drop)

    You are given k identical eggs and a building with n floors labeled from 1
    to n. There exists a floor f, where 0 <= f <= n, such that any egg dropped
    from a floor higher than f will break, and any egg dropped at or below floor
    f will not break.

    In each move, you may take an unbroken egg and drop it from any floor x
    (where 1 <= x <= n). If the egg breaks, you can no longer use it. If the egg
    does not break, you may reuse it in later moves.

    Return the minimum number of moves that you need to determine with
    certainty what the value of f is (that is, the number of moves needed in
    the worst case when you drop the eggs as well as possible).

    Constraints:
        1 <= k <= 100
        1 <= n <= 10^4

    The program prints the fast answer followed by the classic DP answer in
    brackets; both are always equal.

    Input:  k = 1, n = 2      Output: 2
    Explanation: drop from floor 1. If it breaks, f = 0. Otherwise drop from
                 floor 2. If it breaks, f = 1, otherwise f = 2.

    Input:  k = 2, n = 6      Output: 3

    Input:  k = 3, n = 14     Output: 4

    Input:  k = 1, n = 1      Output: 1
    Explanation: one drop from floor 1 tells whether f is 0 or 1.

    Input:  k = 2, n = 100    Output: 14
    Explanation: the classic "two eggs, 100 floors" puzzle: drop from floors
                 14, 27, 39, ... and use the second egg one floor at a time.

    Input:  k = 4, n = 20     Output: 5
*/

#include <iostream>
#include <vector>
using namespace std;

// Classic DP: dp[e][f] = min over the first drop floor x of 1 + max(egg breaks: dp[e-1][x-1],
// egg survives: dp[e][f-x]). O(k * n^2), fine for small inputs
int eggDropClassic(int k, int n) {
    vector<vector<int>> dp(k + 1, vector<int>(n + 1, 0));
    for (int f = 1; f <= n; f++) dp[1][f] = f;

    for (int e = 2; e <= k; e++) {
        for (int f = 1; f <= n; f++) {
            dp[e][f] = f;
            for (int x = 1; x <= f; x++) {
                int worst = 1 + max(dp[e - 1][x - 1], dp[e][f - x]);
                if (worst < dp[e][f]) dp[e][f] = worst;
            }
        }
    }
    return dp[k][n];
}

// Turned around: floors[e] = most floors that can be checked with e eggs and m moves.
// One drop splits into "breaks" (e - 1 eggs) and "survives" (e eggs) plus the floor itself: O(k * answer)
int superEggDrop(int k, int n) {
    vector<long long> floors(k + 1, 0);
    int moves = 0;
    while (floors[k] < n) {
        moves++;
        for (int e = k; e >= 1; e--) {
            floors[e] = floors[e] + floors[e - 1] + 1;
        }
    }
    return moves;
}

int main() {
    cout << superEggDrop(1, 2) << " (classic: " << eggDropClassic(1, 2) << ")" << endl;
    cout << superEggDrop(2, 6) << " (classic: " << eggDropClassic(2, 6) << ")" << endl;
    cout << superEggDrop(3, 14) << " (classic: " << eggDropClassic(3, 14) << ")" << endl;
    cout << superEggDrop(1, 1) << " (classic: " << eggDropClassic(1, 1) << ")" << endl;
    cout << superEggDrop(2, 100) << " (classic: " << eggDropClassic(2, 100) << ")" << endl;
    cout << superEggDrop(4, 20) << " (classic: " << eggDropClassic(4, 20) << ")" << endl;
    return 0;
}
