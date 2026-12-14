/*
    Subset Sum and Partition Equal Subset Sum (LeetCode 416)

    Subset Sum: return true if some subset of nums adds up to target.
        Input:  nums = [3, 34, 4, 12, 5, 2], target = 9      Output: true
        Input:  nums = [3, 34, 4, 12, 5, 2], target = 30     Output: false

    Partition: return true if nums can be split into two subsets with equal sums.
        Input:  nums = [1, 5, 11, 5]     Output: true   ([1, 5, 5] and [11])
        Input:  nums = [1, 2, 3, 5]      Output: false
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
    cout << canPartition({1, 5, 11, 5}) << endl;
    cout << canPartition({1, 2, 3, 5}) << endl;
    return 0;
}
