/*
    Rotate Array (LeetCode 189)

    Given an integer array nums, rotate the array to the right by k steps,
    where k is non-negative. One step moves every element one position to the
    right, and the last element moves to the front.

    The rotation must change nums in place. k can be larger than the length of
    the array, in which case rotating by k is the same as rotating by
    k % nums.length.

    Follow-up: can you do it in place with O(1) extra space?

    Constraints:
        1 <= nums.length <= 10^5
        -2^31 <= nums[i] <= 2^31 - 1
        0 <= k <= 10^5

    Input:  nums = [1, 2, 3, 4, 5, 6, 7], k = 3
    Output: [5, 6, 7, 1, 2, 3, 4]
    Explanation: one step gives [7, 1, 2, 3, 4, 5, 6], two give [6, 7, 1, 2, 3, 4, 5],
    three give [5, 6, 7, 1, 2, 3, 4].

    Input:  nums = [-1, -100, 3, 99], k = 2
    Output: [3, 99, -1, -100]

    Input:  nums = [1, 2], k = 0
    Output: [1, 2]
    Explanation: rotating by 0 steps leaves the array unchanged.

    Input:  nums = [1, 2, 3], k = 4
    Output: [3, 1, 2]
    Explanation: 4 steps on 3 elements is the same as 4 % 3 = 1 step.

    Input:  nums = [5], k = 100
    Output: [5]

    Input:  nums = [1, 2, 3, 4], k = 4
    Output: [1, 2, 3, 4]
    Explanation: rotating by the full length brings every element back to its place.
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Reverse the whole array, then reverse the first k and the remaining n - k: O(n), O(1) space
void rotate(vector<int>& nums, int k) {
    int n = nums.size();
    k %= n;

    reverse(nums.begin(), nums.end());
    reverse(nums.begin(), nums.begin() + k);
    reverse(nums.begin() + k, nums.end());
}

int main() {
    vector<int> ks = {3, 2, 0, 4, 100, 4};
    vector<vector<int>> tests = {
        {1, 2, 3, 4, 5, 6, 7},
        {-1, -100, 3, 99},
        {1, 2},
        {1, 2, 3},
        {5},
        {1, 2, 3, 4}
    };

    for (int t = 0; t < (int)tests.size(); t++) {
        vector<int>& nums = tests[t];
        rotate(nums, ks[t]);

        cout << "[";
        for (int i = 0; i < (int)nums.size(); i++) {
            if (i > 0) cout << ", ";
            cout << nums[i];
        }
        cout << "]" << endl;
    }
    return 0;
}
