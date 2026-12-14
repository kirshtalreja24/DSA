/*
    Search Insert Position (LeetCode 35)

    Given a sorted array of distinct integers and a target, return the index of
    target if found, otherwise the index where it would be inserted in order.

    Input:  nums = [1, 3, 5, 6], target = 5
    Output: 2

    Input:  nums = [1, 3, 5, 6], target = 2
    Output: 1

    Input:  nums = [1, 3, 5, 6], target = 7
    Output: 4
*/

#include <iostream>
#include <vector>
using namespace std;

// Lower bound: the first index whose value is >= target: O(log n)
int searchInsert(const vector<int>& nums, int target) {
    int low = 0, high = nums.size() - 1;
    int ans = nums.size();

    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (nums[mid] >= target) {
            ans = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    return ans;
}

int main() {
    vector<int> nums = {1, 3, 5, 6};
    cout << searchInsert(nums, 5) << endl;
    cout << searchInsert(nums, 2) << endl;
    cout << searchInsert(nums, 7) << endl;
    return 0;
}
