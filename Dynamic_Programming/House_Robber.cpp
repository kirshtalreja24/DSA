/*
    House Robber (LeetCode 198) and House Robber II (LeetCode 213)

    House Robber: you are a professional robber planning to rob houses along a
    street. Each house has a certain amount of money stashed. The only thing
    stopping you from robbing every house is that adjacent houses have security
    systems connected, and the police are automatically contacted if two
    adjacent houses are broken into on the same night. Given an integer array
    nums representing the amount of money in each house, return the maximum
    amount of money you can rob tonight without alerting the police.

    Constraints:
        1 <= nums.length <= 100
        0 <= nums[i] <= 400

    Input:  nums = [1, 2, 3, 1]         Output: 4
    Explanation: rob house 1 (money = 1) and house 3 (money = 3): 1 + 3 = 4.

    Input:  nums = [2, 7, 9, 3, 1]      Output: 12
    Explanation: rob houses 1, 3 and 5: 2 + 9 + 1 = 12.

    Input:  nums = [5]                  Output: 5

    Input:  nums = [2, 1, 1, 2]         Output: 4
    Explanation: rob the first and the last house; skipping two in a row is allowed.

    Input:  nums = [0, 0]               Output: 0

    House Robber II: the same problem, but all houses are arranged in a circle,
    so the first house is the neighbour of the last one. Adjacent houses still
    cannot both be robbed. Return the maximum amount of money you can rob
    tonight without alerting the police.

    Constraints:
        1 <= nums.length <= 100
        0 <= nums[i] <= 1000

    Input:  nums = [2, 3, 2]            Output: 3
    Explanation: houses 1 and 3 are adjacent in the circle, so rob only house 2.

    Input:  nums = [1, 2, 3, 1]         Output: 4
    Explanation: rob house 1 (money = 1) and house 3 (money = 3).

    Input:  nums = [1, 2, 3]            Output: 3

    Input:  nums = [5]                  Output: 5

    Input:  nums = [200, 3, 140, 20, 10]    Output: 340
    Explanation: rob houses 1 and 3; house 5 cannot join because it touches house 1.
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// best(i) = max(skip house i, rob house i + best(i - 2)) over nums[lo..hi]: O(n), O(1) space
int robRange(const vector<int>& nums, int lo, int hi) {
    int prev2 = 0, prev1 = 0;
    for (int i = lo; i <= hi; i++) {
        int curr = max(prev1, nums[i] + prev2);
        prev2 = prev1;
        prev1 = curr;
    }
    return prev1;
}

int rob(const vector<int>& nums) {
    return robRange(nums, 0, nums.size() - 1);
}

// In a circle the first and last houses cannot both be robbed: try without the last, then without the first
int robCircle(const vector<int>& nums) {
    int n = nums.size();
    if (n == 1) return nums[0];
    return max(robRange(nums, 0, n - 2), robRange(nums, 1, n - 1));
}

int main() {
    cout << rob({1, 2, 3, 1}) << endl;
    cout << rob({2, 7, 9, 3, 1}) << endl;
    cout << rob({5}) << endl;
    cout << rob({2, 1, 1, 2}) << endl;
    cout << rob({0, 0}) << endl;
    cout << robCircle({2, 3, 2}) << endl;
    cout << robCircle({1, 2, 3, 1}) << endl;
    cout << robCircle({1, 2, 3}) << endl;
    cout << robCircle({5}) << endl;
    cout << robCircle({200, 3, 140, 20, 10}) << endl;
    return 0;
}
