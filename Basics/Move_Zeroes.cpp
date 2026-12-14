/*
    Move Zeroes (LeetCode 283)

    Given an integer array nums, move all 0s to the end of it while keeping the
    relative order of the non-zero elements.

    You must do this in place, without making a copy of the array.

    Follow-up: can you minimize the total number of operations done?

    Constraints:
        1 <= nums.length <= 10^4
        -2^31 <= nums[i] <= 2^31 - 1

    Input:  nums = [0, 1, 0, 3, 12]
    Output: [1, 3, 12, 0, 0]

    Input:  nums = [0]
    Output: [0]

    Input:  nums = [1, 2, 3]
    Output: [1, 2, 3]
    Explanation: there are no zeros, so the array does not change.

    Input:  nums = [0, 0, 0]
    Output: [0, 0, 0]

    Input:  nums = [-1, 0, 0, -2, 5]
    Output: [-1, -2, 5, 0, 0]
    Explanation: negative values are non-zero and keep their order.

    Input:  nums = [4, 0, 4, 0]
    Output: [4, 4, 0, 0]
*/

#include <iostream>
#include <vector>
using namespace std;

// Swaps each non-zero element forward to the next free position: O(n)
void moveZeroes(vector<int>& nums) {
    int pos = 0;
    for (int i = 0; i < (int)nums.size(); i++) {
        if (nums[i] != 0) {
            swap(nums[pos++], nums[i]);
        }
    }
}

void print(const vector<int>& nums) {
    cout << "[";
    for (int i = 0; i < (int)nums.size(); i++) {
        if (i > 0) cout << ", ";
        cout << nums[i];
    }
    cout << "]" << endl;
}

int main() {
    vector<vector<int>> tests = {
        {0, 1, 0, 3, 12},
        {0},
        {1, 2, 3},
        {0, 0, 0},
        {-1, 0, 0, -2, 5},
        {4, 0, 4, 0}
    };

    for (auto& nums : tests) {
        moveZeroes(nums);
        print(nums);
    }
    return 0;
}
