/*
    Egg Dropping Puzzle (LeetCode 887, Super Egg Drop)

    With k eggs and a building of n floors, find the minimum number of drops
    needed in the worst case to find the highest floor from which an egg does
    not break.

    Input:  k = 1, n = 2      Output: 2
    Input:  k = 2, n = 6      Output: 3
    Input:  k = 3, n = 14     Output: 4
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
    return 0;
}
