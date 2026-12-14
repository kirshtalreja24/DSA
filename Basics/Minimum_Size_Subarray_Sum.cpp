/*
    Minimum Size Subarray Sum (LeetCode 209)

    Given an array of positive integers and a target, return the minimal length of
    a contiguous subarray whose sum is >= target, or 0 if there is none.

    Input:  target = 7, nums = [2, 3, 1, 2, 4, 3]
    Output: 2
    (the subarray [4, 3])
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
    vector<int> nums = {2, 3, 1, 2, 4, 3};
    cout << minSubArrayLen(7, nums) << endl;
    return 0;
}
