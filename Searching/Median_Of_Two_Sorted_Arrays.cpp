/*
    Median of Two Sorted Arrays (LeetCode 4)

    Given two sorted arrays nums1 and nums2 of size m and n respectively, return
    the median of the two sorted arrays.

    The overall run time complexity should be O(log(m + n)). This solution runs in
    O(log(min(m, n))).

    Constraints:
    nums1.length == m
    nums2.length == n
    0 <= m <= 1000
    0 <= n <= 1000
    1 <= m + n <= 2000
    -10^6 <= nums1[i], nums2[i] <= 10^6

    Input:  nums1 = [1, 3], nums2 = [2]
    Output: 2.0
    Explanation: merged array = [1, 2, 3] and median is 2.

    Input:  nums1 = [1, 2], nums2 = [3, 4]
    Output: 2.5
    Explanation: merged array = [1, 2, 3, 4] and median is (2 + 3) / 2 = 2.5.

    Input:  nums1 = [0, 0], nums2 = [0, 0]
    Output: 0.0

    Input:  nums1 = [], nums2 = [1]
    Output: 1.0
    Explanation: one array is empty.

    Input:  nums1 = [2], nums2 = []
    Output: 2.0

    Input:  nums1 = [1, 2], nums2 = [3, 4, 5]
    Output: 3.0
*/

#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

// Binary search how many elements of the smaller array go into the left half,
// until every element on the left is <= every element on the right
double findMedianSortedArrays(const vector<int>& nums1, const vector<int>& nums2) {
    if (nums1.size() > nums2.size()) return findMedianSortedArrays(nums2, nums1);

    int m = nums1.size(), n = nums2.size();
    int leftSize = (m + n + 1) / 2;
    int low = 0, high = m;

    while (low <= high) {
        int cut1 = low + (high - low) / 2;
        int cut2 = leftSize - cut1;

        int left1 = cut1 == 0 ? INT_MIN : nums1[cut1 - 1];
        int left2 = cut2 == 0 ? INT_MIN : nums2[cut2 - 1];
        int right1 = cut1 == m ? INT_MAX : nums1[cut1];
        int right2 = cut2 == n ? INT_MAX : nums2[cut2];

        if (left1 <= right2 && left2 <= right1) {
            if ((m + n) % 2 == 1) return max(left1, left2);
            return (max(left1, left2) + (double)min(right1, right2)) / 2.0;
        }

        if (left1 > right2) {
            high = cut1 - 1;
        } else {
            low = cut1 + 1;
        }
    }
    return 0.0;
}

int main() {
    cout << fixed;
    cout.precision(1);
    cout << findMedianSortedArrays({1, 3}, {2}) << endl;
    cout << findMedianSortedArrays({1, 2}, {3, 4}) << endl;
    cout << findMedianSortedArrays({0, 0}, {0, 0}) << endl;
    cout << findMedianSortedArrays({}, {1}) << endl;
    cout << findMedianSortedArrays({2}, {}) << endl;
    cout << findMedianSortedArrays({1, 2}, {3, 4, 5}) << endl;
    return 0;
}
