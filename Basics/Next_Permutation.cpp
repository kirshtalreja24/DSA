/*
    Next Permutation (LeetCode 31)

    Rearrange the numbers into the next lexicographically greater permutation,
    in place. If it is the largest permutation, rearrange to the smallest (sorted).

    Input:  nums = [1, 2, 3]
    Output: [1, 3, 2]

    Input:  nums = [3, 2, 1]
    Output: [1, 2, 3]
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
    for (int x : nums) cout << x << " ";
    cout << endl;
}

int main() {
    vector<int> a = {1, 2, 3};
    nextPermutation(a);
    print(a);

    vector<int> b = {3, 2, 1};
    nextPermutation(b);
    print(b);
    return 0;
}
