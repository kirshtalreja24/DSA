/*
    Longest Increasing Subsequence (LeetCode 300)

    Return the length of the longest strictly increasing subsequence.

    Input:  nums = [10, 9, 2, 5, 3, 7, 101, 18]
    Output: 4
    (2, 3, 7, 101)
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
    vector<int> nums = {10, 9, 2, 5, 3, 7, 101, 18};
    cout << lisDP(nums) << " (binary search: " << lisBinarySearch(nums) << ")" << endl;
    return 0;
}
