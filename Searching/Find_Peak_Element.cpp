/*
    Find Peak Element (LeetCode 162)

    A peak element is strictly greater than its neighbours (nums[-1] and nums[n]
    count as minus infinity). Return the index of any peak in O(log n).

    Input:  nums = [1, 2, 3, 1]
    Output: 2

    Input:  nums = [1, 2, 1, 3, 5, 6, 4]
    Output: 5
    (index 1 is also a valid answer)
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
    return 0;
}
