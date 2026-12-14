/*
    House Robber (LeetCode 198) and House Robber II (LeetCode 213)

    You cannot rob two adjacent houses. Return the maximum amount you can rob.
    In House Robber II the houses are in a circle, so the first and last house
    are also adjacent.

    Input:  nums = [1, 2, 3, 1]         Output: 4
    Input:  nums = [2, 7, 9, 3, 1]      Output: 12

    II:
    Input:  nums = [2, 3, 2]            Output: 3
    Input:  nums = [1, 2, 3, 1]         Output: 4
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
    cout << robCircle({2, 3, 2}) << endl;
    cout << robCircle({1, 2, 3, 1}) << endl;
    return 0;
}
