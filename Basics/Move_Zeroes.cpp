/*
    Move Zeroes (LeetCode 283)

    Move all 0s to the end of the array in place, keeping the relative order of
    the non-zero elements.

    Input:  nums = [0, 1, 0, 3, 12]
    Output: [1, 3, 12, 0, 0]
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

int main() {
    vector<int> nums = {0, 1, 0, 3, 12};
    moveZeroes(nums);

    for (int x : nums) cout << x << " ";
    cout << endl;
    return 0;
}
