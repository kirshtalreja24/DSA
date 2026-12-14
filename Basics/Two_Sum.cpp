/*
    Two Sum (LeetCode 1)

    Given an array of integers nums and an integer target, return the indices of
    the two numbers that add up to target. Each input has exactly one solution,
    and the same element cannot be used twice.

    Input:  nums = [2, 7, 11, 15], target = 9
    Output: [0, 1]
*/

#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

// Stores each value's index and checks if the needed complement was already seen: O(n)
vector<int> twoSum(const vector<int>& nums, int target) {
    unordered_map<int, int> seen;

    for (int i = 0; i < (int)nums.size(); i++) {
        int need = target - nums[i];
        if (seen.count(need)) {
            return {seen[need], i};
        }
        seen[nums[i]] = i;
    }
    return {};
}

int main() {
    vector<int> nums = {2, 7, 11, 15};
    vector<int> ans = twoSum(nums, 9);

    cout << "[" << ans[0] << ", " << ans[1] << "]" << endl;
    return 0;
}
