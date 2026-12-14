/*
    Majority Element (LeetCode 169)

    Given an array nums of size n, return the majority element.

    The majority element is the element that appears more than floor(n / 2)
    times. You may assume that the majority element always exists in the array.

    Follow-up: solve it in O(n) time and O(1) extra space.

    Constraints:
        n == nums.length
        1 <= n <= 5 * 10^4
        -10^9 <= nums[i] <= 10^9

    Input:  nums = [3, 2, 3]
    Output: 3

    Input:  nums = [2, 2, 1, 1, 1, 2, 2]
    Output: 2
    Explanation: 2 appears 4 times, which is more than 7 / 2.

    Input:  nums = [7]
    Output: 7
    Explanation: a single element is always the majority.

    Input:  nums = [5, 5, 5, 5]
    Output: 5

    Input:  nums = [-1, 5, -1, -1]
    Output: -1
    Explanation: -1 appears 3 times out of 4.

    Input:  nums = [1000000000, -1000000000, 1000000000]
    Output: 1000000000
*/

#include <iostream>
#include <vector>
using namespace std;

// Boyer-Moore voting: a different element cancels one vote of the candidate: O(n), O(1) space
int majorityElement(const vector<int>& nums) {
    int candidate = 0;
    int count = 0;

    for (int x : nums) {
        if (count == 0) candidate = x;
        count += (x == candidate) ? 1 : -1;
    }
    return candidate;
}

int main() {
    vector<vector<int>> tests = {
        {3, 2, 3},
        {2, 2, 1, 1, 1, 2, 2},
        {7},
        {5, 5, 5, 5},
        {-1, 5, -1, -1},
        {1000000000, -1000000000, 1000000000}
    };

    for (auto& nums : tests) {
        cout << majorityElement(nums) << endl;
    }
    return 0;
}
