/*
    Two Sum (LeetCode 1)

    Given an array of integers nums and an integer target, return the indices
    of the two numbers such that they add up to target.

    You may assume that each input has exactly one solution, and you may not
    use the same element twice. The answer can be returned in any order; here
    the smaller index is listed first.

    Follow-up: can you find an algorithm that is faster than O(n^2)?

    Constraints:
        2 <= nums.length <= 10^4
        -10^9 <= nums[i] <= 10^9
        -10^9 <= target <= 10^9
        Only one valid answer exists.

    Input:  nums = [2, 7, 11, 15], target = 9
    Output: [0, 1]
    Explanation: nums[0] + nums[1] = 2 + 7 = 9.

    Input:  nums = [3, 2, 4], target = 6
    Output: [1, 2]
    Explanation: index 0 cannot be used twice, so 3 + 3 is not allowed.

    Input:  nums = [3, 3], target = 6
    Output: [0, 1]
    Explanation: equal values at different indices are allowed.

    Input:  nums = [-3, 4, 3, 90], target = 0
    Output: [0, 2]

    Input:  nums = [0, 4, 3, 0], target = 0
    Output: [0, 3]

    Input:  nums = [1000000000, -1000000000, 999999999, 1], target = 1000000000
    Output: [2, 3]
    Explanation: target - nums[1] = 2 * 10^9, which does not fit in a 32-bit int.
*/

#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

// Stores each value's index and checks if the needed complement was already seen: O(n)
vector<int> twoSum(const vector<int>& nums, int target) {
    unordered_map<long long, int> seen;

    for (int i = 0; i < (int)nums.size(); i++) {
        long long need = (long long)target - nums[i];
        if (seen.count(need)) {
            return {seen[need], i};
        }
        seen[nums[i]] = i;
    }
    return {};
}

int main() {
    vector<int> targets = {9, 6, 6, 0, 0, 1000000000};
    vector<vector<int>> tests = {
        {2, 7, 11, 15},
        {3, 2, 4},
        {3, 3},
        {-3, 4, 3, 90},
        {0, 4, 3, 0},
        {1000000000, -1000000000, 999999999, 1}
    };

    for (int i = 0; i < (int)tests.size(); i++) {
        vector<int> ans = twoSum(tests[i], targets[i]);
        cout << "[" << ans[0] << ", " << ans[1] << "]" << endl;
    }
    return 0;
}
