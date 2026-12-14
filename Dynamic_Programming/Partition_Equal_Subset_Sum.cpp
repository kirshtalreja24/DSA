/*
    Subset Sum (GeeksforGeeks) and Partition Equal Subset Sum (LeetCode 416)

    Subset Sum: given an array of positive integers arr[] and a value target,
    determine if there is a subset of the array whose elements add up exactly
    to target. Each element can be used at most once. Return true if such a
    subset exists, otherwise false.

    Constraints:
        1 <= arr.size() <= 200
        1 <= arr[i] <= 200
        1 <= target <= 10^4

        Input:  nums = [3, 34, 4, 12, 5, 2], target = 9      Output: true
        Explanation: 4 + 5 = 9

        Input:  nums = [3, 34, 4, 12, 5, 2], target = 30     Output: false
        Explanation: no subset adds up to 30.

        Input:  nums = [1, 2, 3], target = 6                 Output: true
        Explanation: the whole array, 1 + 2 + 3 = 6.

        Input:  nums = [5], target = 5                       Output: true

        Input:  nums = [2, 4, 6], target = 5                 Output: false
        Explanation: every subset of even numbers has an even sum.

    Partition Equal Subset Sum: given an integer array nums, return true if you
    can partition the array into two subsets such that the sum of the elements
    in both subsets is equal, or false otherwise. Every element must go into
    exactly one of the two subsets.

    Constraints:
        1 <= nums.length <= 200
        1 <= nums[i] <= 100

        Input:  nums = [1, 5, 11, 5]       Output: true
        Explanation: [1, 5, 5] and [11]

        Input:  nums = [1, 2, 3, 5]        Output: false
        Explanation: the total is 11, which is odd, so equal halves are impossible.

        Input:  nums = [1]                 Output: false
        Explanation: a single element cannot be split into two equal halves.

        Input:  nums = [2, 2]              Output: true
        Explanation: [2] and [2]

        Input:  nums = [3, 3, 3, 4, 5]     Output: true
        Explanation: [3, 3, 3] and [4, 5], both sum to 9.
*/

#include <iostream>
#include <vector>
#include <numeric>
using namespace std;

// dp[s] = true if some subset of the items seen so far sums to s.
// Going from high to low sums keeps each item used at most once: O(n * target)
bool subsetSum(const vector<int>& nums, int target) {
    vector<bool> dp(target + 1, false);
    dp[0] = true;
    for (int x : nums) {
        for (int s = target; s >= x; s--) {
            if (dp[s - x]) dp[s] = true;
        }
    }
    return dp[target];
}

// Equal halves exist only if the total is even and some subset reaches half of it
bool canPartition(const vector<int>& nums) {
    int total = accumulate(nums.begin(), nums.end(), 0);
    return total % 2 == 0 && subsetSum(nums, total / 2);
}

int main() {
    cout << boolalpha;
    cout << subsetSum({3, 34, 4, 12, 5, 2}, 9) << endl;
    cout << subsetSum({3, 34, 4, 12, 5, 2}, 30) << endl;
    cout << subsetSum({1, 2, 3}, 6) << endl;
    cout << subsetSum({5}, 5) << endl;
    cout << subsetSum({2, 4, 6}, 5) << endl;
    cout << canPartition({1, 5, 11, 5}) << endl;
    cout << canPartition({1, 2, 3, 5}) << endl;
    cout << canPartition({1}) << endl;
    cout << canPartition({2, 2}) << endl;
    cout << canPartition({3, 3, 3, 4, 5}) << endl;
    return 0;
}
