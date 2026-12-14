/*
    Find First and Last Position of Element in Sorted Array (LeetCode 34)

    Given a sorted array and a target, return the first and last index of target,
    or [-1, -1] if it is not present. The solution must run in O(log n).

    Input:  nums = [5, 7, 7, 8, 8, 10], target = 8
    Output: [3, 4]

    Input:  nums = [5, 7, 7, 8, 8, 10], target = 6
    Output: [-1, -1]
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
    return 0;
}
