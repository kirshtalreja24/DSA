/*
    Burst Balloons (LeetCode 312)

    Bursting balloon i earns nums[left] * nums[i] * nums[right], where left and
    right are its current neighbours (outside the array counts as 1). Return the
    maximum coins from bursting all balloons.

    Input:  nums = [3, 1, 5, 8]
    Output: 167
    (3*1*5 + 3*5*8 + 1*3*8 + 1*8*1)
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
    return 0;
}
