/*
    Find First and Last Position of Element in Sorted Array (LeetCode 34)

    Given an array of integers nums sorted in non-decreasing order, find the
    starting and ending position of a given target value.

    If target is not found in the array, return [-1, -1].

    You must write an algorithm with O(log n) runtime complexity.

    Constraints:
    0 <= nums.length <= 10^5
    -10^9 <= nums[i] <= 10^9
    nums is a non-decreasing array
    -10^9 <= target <= 10^9

    Input:  nums = [5, 7, 7, 8, 8, 10], target = 8
    Output: [3, 4]

    Input:  nums = [5, 7, 7, 8, 8, 10], target = 6
    Output: [-1, -1]

    Input:  nums = [], target = 0
    Output: [-1, -1]

    Input:  nums = [1], target = 1
    Output: [0, 0]

    Input:  nums = [2, 2, 2, 2], target = 2
    Output: [0, 3]
    Explanation: every element is the target.

    Input:  nums = [5, 7, 7, 8, 8, 10], target = 10
    Output: [5, 5]
    Explanation: the target is the last element.
*/

#include <iostream>
#include <vector>
using namespace std;

// Binary search that keeps going left (first) or right (last) after a match
int findBound(const vector<int>& nums, int target, bool first) {
    int low = 0, high = nums.size() - 1;
    int ans = -1;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (nums[mid] == target) {
            ans = mid;
            if (first) high = mid - 1;
            else low = mid + 1;
        } else if (nums[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return ans;
}

vector<int> searchRange(const vector<int>& nums, int target) {
    return {findBound(nums, target, true), findBound(nums, target, false)};
}

int main() {
    vector<int> nums = {5, 7, 7, 8, 8, 10};

    vector<int> a = searchRange(nums, 8);
    cout << "[" << a[0] << ", " << a[1] << "]" << endl;

    vector<int> b = searchRange(nums, 6);
    cout << "[" << b[0] << ", " << b[1] << "]" << endl;

    vector<int> c = searchRange({}, 0);
    cout << "[" << c[0] << ", " << c[1] << "]" << endl;

    vector<int> d = searchRange({1}, 1);
    cout << "[" << d[0] << ", " << d[1] << "]" << endl;

    vector<int> e = searchRange({2, 2, 2, 2}, 2);
    cout << "[" << e[0] << ", " << e[1] << "]" << endl;

    vector<int> f = searchRange(nums, 10);
    cout << "[" << f[0] << ", " << f[1] << "]" << endl;
    return 0;
}
