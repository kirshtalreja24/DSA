/*
    Merge Sorted Array (LeetCode 88)

    nums1 has length m + n: its first m elements are sorted and the last n are
    empty (0). nums2 has n sorted elements. Merge nums2 into nums1 in place so
    that nums1 is sorted.

    Input:  nums1 = [1, 2, 3, 0, 0, 0], m = 3, nums2 = [2, 5, 6], n = 3
    Output: [1, 2, 2, 3, 5, 6]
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

int main() {
    vector<int> nums1 = {1, 2, 3, 0, 0, 0};
    merge(nums1, 3, {2, 5, 6}, 3);

    for (int x : nums1) cout << x << " ";
    cout << endl;
    return 0;
}
