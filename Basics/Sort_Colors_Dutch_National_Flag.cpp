/*
    Sort Colors (LeetCode 75)

    The array contains only 0s, 1s and 2s. Sort it in place in one pass without
    using a library sort.

    Input:  nums = [2, 0, 2, 1, 1, 0]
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
    vector<int> nums = {2, 0, 2, 1, 1, 0};
    sortColors(nums);

    for (int x : nums) cout << x << " ";
    cout << endl;
    return 0;
}
