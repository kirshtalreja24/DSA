/*
    Merge Sorted Array (LeetCode 88)

    You are given two integer arrays nums1 and nums2, sorted in non-decreasing
    order, and two integers m and n, the number of elements in nums1 and nums2.

    Merge nums2 into nums1 so that nums1 becomes a single array sorted in
    non-decreasing order. The result is not returned: it must be stored inside
    nums1. To allow this, nums1 has length m + n, where the first m elements are
    the ones to merge and the last n elements are set to 0 and should be ignored.
    nums2 has length n.

    Follow up: can you do it in O(m + n) time?

    Constraints:
    nums1.length == m + n
    nums2.length == n
    0 <= m, n <= 200
    1 <= m + n <= 200
    -10^9 <= nums1[i], nums2[j] <= 10^9

    Input:  nums1 = [1, 2, 3, 0, 0, 0], m = 3, nums2 = [2, 5, 6], n = 3
    Output: [1, 2, 2, 3, 5, 6]

    Input:  nums1 = [1], m = 1, nums2 = [], n = 0
    Output: [1]
    Explanation: nums2 is empty, so nums1 stays the same.

    Input:  nums1 = [0], m = 0, nums2 = [1], n = 1
    Output: [1]
    Explanation: m = 0, so the 0 in nums1 is only free space.

    Input:  nums1 = [4, 5, 6, 0, 0, 0], m = 3, nums2 = [1, 2, 3], n = 3
    Output: [1, 2, 3, 4, 5, 6]

    Input:  nums1 = [-1, 0, 0, 3, 3, 3, 0, 0, 0], m = 6, nums2 = [1, 2, 2], n = 3
    Output: [-1, 0, 0, 1, 2, 2, 3, 3, 3]
*/

#include <iostream>
#include <vector>
using namespace std;

// Fills nums1 from the back with the larger of the two current elements: O(m + n), no extra space
void merge(vector<int>& nums1, int m, const vector<int>& nums2, int n) {
    int i = m - 1, j = n - 1, k = m + n - 1;

    while (j >= 0) {
        if (i >= 0 && nums1[i] > nums2[j]) {
            nums1[k--] = nums1[i--];
        } else {
            nums1[k--] = nums2[j--];
        }
    }
}

void printArray(const vector<int>& nums) {
    cout << "[";
    for (int i = 0; i < (int)nums.size(); i++) {
        if (i > 0) cout << ", ";
        cout << nums[i];
    }
    cout << "]" << endl;
}

int main() {
    vector<int> a = {1, 2, 3, 0, 0, 0};
    merge(a, 3, {2, 5, 6}, 3);
    printArray(a);

    vector<int> b = {1};
    merge(b, 1, {}, 0);
    printArray(b);

    vector<int> c = {0};
    merge(c, 0, {1}, 1);
    printArray(c);

    vector<int> d = {4, 5, 6, 0, 0, 0};
    merge(d, 3, {1, 2, 3}, 3);
    printArray(d);

    vector<int> e = {-1, 0, 0, 3, 3, 3, 0, 0, 0};
    merge(e, 6, {1, 2, 2}, 3);
    printArray(e);
    return 0;
}
