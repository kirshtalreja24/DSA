/*
    Product of Array Except Self (LeetCode 238)

    Given an integer array nums, return an array answer such that answer[i] is
    equal to the product of all the elements of nums except nums[i].

    The product of any prefix or suffix of nums is guaranteed to fit in a 32-bit
    integer. You must write an algorithm that runs in O(n) time and does not use
    the division operation.

    Follow-up: can you solve it in O(1) extra space? (The output array does not
    count as extra space.)

    Constraints:
        2 <= nums.length <= 10^5
        -30 <= nums[i] <= 30
        The product of any prefix or suffix of nums fits in a 32-bit integer.

    Input:  nums = [1, 2, 3, 4]
    Output: [24, 12, 8, 6]

    Input:  nums = [-1, 1, 0, -3, 3]
    Output: [0, 0, 9, 0, 0]
    Explanation: every product except the one that skips the 0 contains the 0.

    Input:  nums = [5, 7]
    Output: [7, 5]

    Input:  nums = [0, 0, 2]
    Output: [0, 0, 0]
    Explanation: with two zeros, every product contains at least one 0.

    Input:  nums = [-2, -3, 4]
    Output: [-12, -8, 6]

    Input:  nums = [2, 2, 2, 2]
    Output: [8, 8, 8, 8]
*/

#include <iostream>
#include <vector>
using namespace std;

// answer[i] = (product of everything left of i) * (product of everything right of i)
vector<int> productExceptSelf(const vector<int>& nums) {
    int n = nums.size();
    vector<int> answer(n, 1);

    int prefix = 1;
    for (int i = 0; i < n; i++) {
        answer[i] = prefix;
        prefix *= nums[i];
    }

    int suffix = 1;
    for (int i = n - 1; i >= 0; i--) {
        answer[i] *= suffix;
        suffix *= nums[i];
    }
    return answer;
}

int main() {
    vector<vector<int>> tests = {
        {1, 2, 3, 4},
        {-1, 1, 0, -3, 3},
        {5, 7},
        {0, 0, 2},
        {-2, -3, 4},
        {2, 2, 2, 2}
    };

    for (auto& nums : tests) {
        vector<int> answer = productExceptSelf(nums);
        cout << "[";
        for (int i = 0; i < (int)answer.size(); i++) {
            if (i > 0) cout << ", ";
            cout << answer[i];
        }
        cout << "]" << endl;
    }
    return 0;
}
