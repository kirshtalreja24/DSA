/*
    Single Element in a Sorted Array (LeetCode 540)

    In a sorted array every element appears exactly twice, except one element that
    appears once. Find it in O(log n) time and O(1) space.

    Input:  nums = [1, 1, 2, 3, 3, 4, 4, 8, 8]
    Output: 2
*/

#include <iostream>
#include <vector>
using namespace std;

// Before the single element, pairs start at even indices; after it, at odd indices
int singleNonDuplicate(const vector<int>& nums) {
    int low = 0, high = nums.size() - 1;

    while (low < high) {
        int mid = low + (high - low) / 2;
        if (mid % 2 == 1) mid--;

        if (nums[mid] == nums[mid + 1]) {
            low = mid + 2;
        } else {
            high = mid;
        }
    }
    return nums[low];
}

int main() {
    cout << singleNonDuplicate({1, 1, 2, 3, 3, 4, 4, 8, 8}) << endl;
    return 0;
}
