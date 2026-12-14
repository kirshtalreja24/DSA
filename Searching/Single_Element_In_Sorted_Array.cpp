/*
    Single Element in a Sorted Array (LeetCode 540)

    You are given a sorted array consisting of only integers where every element
    appears exactly twice, except for one element which appears exactly once.

    Return the single element that appears only once.

    Your solution must run in O(log n) time and O(1) space.

    Constraints:
    1 <= nums.length <= 10^5
    0 <= nums[i] <= 10^5

    Input:  nums = [1, 1, 2, 3, 3, 4, 4, 8, 8]
    Output: 2

    Input:  nums = [3, 3, 7, 7, 10, 11, 11]
    Output: 10

    Input:  nums = [1]
    Output: 1

    Input:  nums = [1, 2, 2]
    Output: 1
    Explanation: the single element is the first one.

    Input:  nums = [1, 1, 2]
    Output: 2
    Explanation: the single element is the last one.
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
    cout << singleNonDuplicate({3, 3, 7, 7, 10, 11, 11}) << endl;
    cout << singleNonDuplicate({1}) << endl;
    cout << singleNonDuplicate({1, 2, 2}) << endl;
    cout << singleNonDuplicate({1, 1, 2}) << endl;
    return 0;
}
