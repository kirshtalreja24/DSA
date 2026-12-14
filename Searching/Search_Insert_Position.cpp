/*
    Search Insert Position (LeetCode 35)

    Given a sorted array of distinct integers and a target value, return the index
    if the target is found. If not, return the index where it would be if it were
    inserted in order.

    You must write an algorithm with O(log n) runtime complexity.

    Constraints:
    1 <= nums.length <= 10^4
    -10^4 <= nums[i] <= 10^4
    nums contains distinct values sorted in ascending order
    -10^4 <= target <= 10^4

    Input:  nums = [1, 3, 5, 6], target = 5
    Output: 2

    Input:  nums = [1, 3, 5, 6], target = 2
    Output: 1

    Input:  nums = [1, 3, 5, 6], target = 7
    Output: 4
    Explanation: the target is larger than every element, so it goes at the end.

    Input:  nums = [1, 3, 5, 6], target = 0
    Output: 0
    Explanation: the target is smaller than every element, so it goes at the start.

    Input:  nums = [1], target = 1
    Output: 0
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
    cout << searchInsert(nums, 0) << endl;
    cout << searchInsert({1}, 1) << endl;
    return 0;
}
