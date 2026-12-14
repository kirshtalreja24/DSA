/*
    Minimum Size Subarray Sum (LeetCode 209)

    Given an array of positive integers nums and a positive integer target,
    return the minimal length of a subarray whose sum is greater than or equal
    to target. If there is no such subarray, return 0 instead.

    A subarray is a contiguous, non-empty part of the array.

    Follow-up: an O(n) solution exists; an O(n log n) one is also possible.

    Constraints:
        1 <= target <= 10^9
        1 <= nums.length <= 10^5
        1 <= nums[i] <= 10^4

    Input:  target = 7, nums = [2, 3, 1, 2, 4, 3]
    Output: 2
    Explanation: the subarray [4, 3] has sum 7 and is the shortest such subarray.

    Input:  target = 4, nums = [1, 4, 4]
    Output: 1
    Explanation: the single element [4] already reaches the target.

    Input:  target = 11, nums = [1, 1, 1, 1, 1, 1, 1, 1]
    Output: 0
    Explanation: the whole array only sums to 8, so no subarray works.

    Input:  target = 15, nums = [1, 2, 3, 4, 5]
    Output: 5
    Explanation: only the whole array reaches 15.

    Input:  target = 3, nums = [3]
    Output: 1

    Input:  target = 1000000000, nums = [10000, 10000]
    Output: 0
*/

#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

// Variable-size sliding window: grow on the right, shrink from the left while the sum is enough: O(n)
int minSubArrayLen(int target, const vector<int>& nums) {
    int left = 0;
    int sum = 0;
    int best = INT_MAX;

    for (int right = 0; right < (int)nums.size(); right++) {
        sum += nums[right];
        while (sum >= target) {
            best = min(best, right - left + 1);
            sum -= nums[left++];
        }
    }
    return best == INT_MAX ? 0 : best;
}

int main() {
    vector<int> targets = {7, 4, 11, 15, 3, 1000000000};
    vector<vector<int>> tests = {
        {2, 3, 1, 2, 4, 3},
        {1, 4, 4},
        {1, 1, 1, 1, 1, 1, 1, 1},
        {1, 2, 3, 4, 5},
        {3},
        {10000, 10000}
    };

    for (int i = 0; i < (int)tests.size(); i++) {
        cout << minSubArrayLen(targets[i], tests[i]) << endl;
    }
    return 0;
}
