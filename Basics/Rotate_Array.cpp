/*
    Rotate Array (LeetCode 189)

    Rotate the array to the right by k steps, in place.

    Input:  nums = [1, 2, 3, 4, 5, 6, 7], k = 3
    Output: [5, 6, 7, 1, 2, 3, 4]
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
    vector<int> nums = {1, 2, 3, 4, 5, 6, 7};
    rotate(nums, 3);

    for (int x : nums) cout << x << " ";
    cout << endl;
    return 0;
}
