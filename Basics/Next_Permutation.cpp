/*
    Next Permutation (LeetCode 31)

    A permutation of an array of integers is an arrangement of its members into
    a sequence. For example, for arr = [1, 2, 3], all of these are permutations:
    [1, 2, 3], [1, 3, 2], [2, 1, 3], [2, 3, 1], [3, 1, 2], [3, 2, 1].

    The next permutation of an array is the next lexicographically greater
    arrangement of its numbers. If all permutations are sorted in
    lexicographical order, it is the one that comes right after the current
    one. If no greater arrangement exists (the array is in descending order),
    the array must be rearranged to the lowest possible order (ascending).

    Given an array of integers nums, change it to its next permutation.
    The replacement must be in place and use only constant extra memory.

    Constraints:
        1 <= nums.length <= 100
        0 <= nums[i] <= 100

    Input:  nums = [1, 2, 3]
    Output: [1, 3, 2]

    Input:  nums = [3, 2, 1]
    Output: [1, 2, 3]
    Explanation: [3, 2, 1] is the largest permutation, so it wraps around to the smallest.

    Input:  nums = [1, 1, 5]
    Output: [1, 5, 1]

    Input:  nums = [1, 3, 2]
    Output: [2, 1, 3]
    Explanation: 1 is swapped with 2, the smallest larger value on its right, then [3, 1] is reversed.

    Input:  nums = [1]
    Output: [1]

    Input:  nums = [2, 2, 2]
    Output: [2, 2, 2]
    Explanation: all values are equal, so there is only one arrangement.
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Find the first dip from the right, swap it with the next larger element on its right,
// then reverse the suffix to make it as small as possible: O(n)
void nextPermutation(vector<int>& nums) {
    int n = nums.size();
    int i = n - 2;
    while (i >= 0 && nums[i] >= nums[i + 1]) i--;

    if (i >= 0) {
        int j = n - 1;
        while (nums[j] <= nums[i]) j--;
        swap(nums[i], nums[j]);
    }
    reverse(nums.begin() + i + 1, nums.end());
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
        {1, 2, 3},
        {3, 2, 1},
        {1, 1, 5},
        {1, 3, 2},
        {1},
        {2, 2, 2}
    };

    for (auto& nums : tests) {
        nextPermutation(nums);
        print(nums);
    }
    return 0;
}
