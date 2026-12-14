/*
    Find Peak Element (LeetCode 162)

    A peak element is an element that is strictly greater than its neighbors.

    Given a 0-indexed integer array nums, find a peak element and return its index.
    If the array contains multiple peaks, return the index of any of the peaks.

    You may imagine that nums[-1] = nums[n] = minus infinity. In other words, an
    element is always considered strictly greater than a neighbor that is outside
    the array.

    You must write an algorithm that runs in O(log n) time.

    Constraints:
    1 <= nums.length <= 1000
    -2^31 <= nums[i] <= 2^31 - 1
    nums[i] != nums[i + 1] for all valid i

    Input:  nums = [1, 2, 3, 1]
    Output: 2
    Explanation: 3 is a peak element.

    Input:  nums = [1, 2, 1, 3, 5, 6, 4]
    Output: 5
    Explanation: index 1 (value 2) is also a valid answer.

    Input:  nums = [1]
    Output: 0

    Input:  nums = [3, 2, 1]
    Output: 0
    Explanation: the first element is a peak since nums[-1] is minus infinity.

    Input:  nums = [1, 2, 3]
    Output: 2
    Explanation: the last element is a peak since nums[n] is minus infinity.

    Input:  nums = [5, 1, 4, 2]
    Output: 2
    Explanation: index 0 (value 5) is also a valid answer.
*/

#include <iostream>
#include <vector>
using namespace std;

// If the slope goes up at mid, a peak must exist on the right; otherwise on the left (or at mid)
int findPeakElement(const vector<int>& nums) {
    int low = 0, high = nums.size() - 1;

    while (low < high) {
        int mid = low + (high - low) / 2;
        if (nums[mid] < nums[mid + 1]) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }
    return low;
}

int main() {
    cout << findPeakElement({1, 2, 3, 1}) << endl;
    cout << findPeakElement({1, 2, 1, 3, 5, 6, 4}) << endl;
    cout << findPeakElement({1}) << endl;
    cout << findPeakElement({3, 2, 1}) << endl;
    cout << findPeakElement({1, 2, 3}) << endl;
    cout << findPeakElement({5, 1, 4, 2}) << endl;
    return 0;
}
