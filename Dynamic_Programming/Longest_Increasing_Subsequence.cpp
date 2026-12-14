/*
    Longest Increasing Subsequence (LeetCode 300)

    Given an integer array nums, return the length of the longest strictly
    increasing subsequence.

    A subsequence is an array that can be derived from another array by
    deleting some or no elements without changing the order of the remaining
    elements. "Strictly increasing" means every element is larger than the one
    before it, so equal values cannot both be used.

    Follow-up: can you come up with an algorithm that runs in O(n log n) time?

    Constraints:
        1 <= nums.length <= 2500
        -10^4 <= nums[i] <= 10^4

    The program prints the O(n^2) answer followed by the binary search answer
    in brackets; both are always equal.

    Input:  nums = [10, 9, 2, 5, 3, 7, 101, 18]
    Output: 4
    Explanation: [2, 3, 7, 101]

    Input:  nums = [0, 1, 0, 3, 2, 3]
    Output: 4
    Explanation: [0, 1, 2, 3]

    Input:  nums = [7, 7, 7, 7, 7, 7, 7]
    Output: 1
    Explanation: equal values do not form an increasing pair.

    Input:  nums = [5]
    Output: 1

    Input:  nums = [4, 10, 4, 3, 8, 9]
    Output: 3
    Explanation: [4, 8, 9] or [3, 8, 9]

    Input:  nums = [-2, -1]
    Output: 2
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// dp[i] = length of the LIS ending at i = 1 + max dp[j] for j < i with nums[j] < nums[i]: O(n^2)
int lisDP(const vector<int>& nums) {
    int n = nums.size(), best = 0;
    vector<int> dp(n, 1);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) {
            if (nums[j] < nums[i]) dp[i] = max(dp[i], dp[j] + 1);
        }
        best = max(best, dp[i]);
    }
    return best;
}

// tails[k] = smallest possible tail of an increasing subsequence of length k + 1.
// Each number replaces the first tail >= it (binary search): O(n log n)
int lisBinarySearch(const vector<int>& nums) {
    vector<int> tails;
    for (int x : nums) {
        auto it = lower_bound(tails.begin(), tails.end(), x);
        if (it == tails.end()) tails.push_back(x);
        else *it = x;
    }
    return tails.size();
}

int main() {
    vector<vector<int>> tests = {
        {10, 9, 2, 5, 3, 7, 101, 18}, {0, 1, 0, 3, 2, 3}, {7, 7, 7, 7, 7, 7, 7}, {5}, {4, 10, 4, 3, 8, 9}, {-2, -1}};
    for (auto& nums : tests) {
        cout << lisDP(nums) << " (binary search: " << lisBinarySearch(nums) << ")" << endl;
    }
    return 0;
}
