/*
    Sort Colors (LeetCode 75)

    Given an array nums with n objects colored red, white or blue, sort them in
    place so that objects of the same color are adjacent, with the colors in the
    order red, white and blue.

    The integers 0, 1 and 2 represent red, white and blue respectively.
    You must solve this problem without using the library's sort function.

    Follow-up: can you come up with a one-pass algorithm using only constant
    extra space?

    Constraints:
        n == nums.length
        1 <= n <= 300
        nums[i] is either 0, 1 or 2

    Input:  nums = [2, 0, 2, 1, 1, 0]
    Output: [0, 0, 1, 1, 2, 2]

    Input:  nums = [2, 0, 1]
    Output: [0, 1, 2]

    Input:  nums = [0]
    Output: [0]

    Input:  nums = [1, 1, 1]
    Output: [1, 1, 1]
    Explanation: all elements have the same color, so nothing moves.

    Input:  nums = [2, 2, 0, 0]
    Output: [0, 0, 2, 2]
    Explanation: there are no 1s; the 0s and 2s still end up in order.

    Input:  nums = [2, 1, 0, 2, 1, 0]
    Output: [0, 0, 1, 1, 2, 2]
*/

#include <iostream>
#include <vector>
using namespace std;

// Dutch National Flag: [0, low) are 0s, [low, mid) are 1s, (high, n-1] are 2s: O(n)
void sortColors(vector<int>& nums) {
    int low = 0, mid = 0, high = nums.size() - 1;

    while (mid <= high) {
        if (nums[mid] == 0) {
            swap(nums[low++], nums[mid++]);
        } else if (nums[mid] == 1) {
            mid++;
        } else {
            swap(nums[mid], nums[high--]);
        }
    }
}

int main() {
    vector<vector<int>> tests = {
        {2, 0, 2, 1, 1, 0},
        {2, 0, 1},
        {0},
        {1, 1, 1},
        {2, 2, 0, 0},
        {2, 1, 0, 2, 1, 0}
    };

    for (auto& nums : tests) {
        sortColors(nums);

        cout << "[";
        for (int i = 0; i < (int)nums.size(); i++) {
            if (i > 0) cout << ", ";
            cout << nums[i];
        }
        cout << "]" << endl;
    }
    return 0;
}
