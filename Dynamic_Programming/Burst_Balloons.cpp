/*
    Burst Balloons (LeetCode 312)

    You are given n balloons, indexed from 0 to n - 1. Each balloon is painted
    with a number, given by the array nums. You are asked to burst all the
    balloons.

    If you burst the i-th balloon, you get nums[i - 1] * nums[i] * nums[i + 1]
    coins, where i - 1 and i + 1 are the balloons that are currently next to it.
    If i - 1 or i + 1 goes out of bounds of the array, treat it as if there is a
    balloon with a 1 painted on it. After a balloon bursts, its left and right
    neighbours become adjacent.

    Return the maximum coins you can collect by bursting the balloons wisely.

    Constraints:
        n == nums.length
        1 <= n <= 300
        0 <= nums[i] <= 100

    Input:  nums = [3, 1, 5, 8]
    Output: 167
    Explanation: [3, 1, 5, 8] -> [3, 5, 8] -> [3, 8] -> [8] -> []
                 coins = 3*1*5 + 3*5*8 + 1*3*8 + 1*8*1 = 167

    Input:  nums = [1, 5]
    Output: 10
    Explanation: burst 1 (1*1*5 = 5), then 5 (1*5*1 = 5).

    Input:  nums = [5]
    Output: 5

    Input:  nums = [3, 1, 5]
    Output: 35
    Explanation: burst 1 (3*1*5 = 15), then 3 (1*3*5 = 15), then 5 (1*5*1 = 5).

    Input:  nums = [0, 1]
    Output: 1
    Explanation: burst 0 first (0 coins), then 1 (1 coin).

    Input:  nums = [9, 0, 7]
    Output: 72
    Explanation: burst 0 (0), then 7 (9*7*1 = 63), then 9 (1*9*1 = 9).
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Interval DP: choose k as the LAST balloon burst in (i, j); its neighbours are then exactly i and j: O(n^3)
int maxCoins(vector<int> nums) {
    nums.insert(nums.begin(), 1);
    nums.push_back(1);
    int n = nums.size();
    vector<vector<int>> dp(n, vector<int>(n, 0));

    for (int len = 2; len < n; len++) {
        for (int i = 0; i + len < n; i++) {
            int j = i + len;
            for (int k = i + 1; k < j; k++) {
                dp[i][j] = max(dp[i][j], dp[i][k] + dp[k][j] + nums[i] * nums[k] * nums[j]);
            }
        }
    }
    return dp[0][n - 1];
}

int main() {
    cout << maxCoins({3, 1, 5, 8}) << endl;
    cout << maxCoins({1, 5}) << endl;
    cout << maxCoins({5}) << endl;
    cout << maxCoins({3, 1, 5}) << endl;
    cout << maxCoins({0, 1}) << endl;
    cout << maxCoins({9, 0, 7}) << endl;
    return 0;
}
