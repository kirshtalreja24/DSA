/*
    Reverse Pairs (LeetCode 493)

    Given an integer array nums, return the number of reverse pairs in the array.

    A reverse pair is a pair (i, j) where:
    - 0 <= i < j < nums.length, and
    - nums[i] > 2 * nums[j].

    Note that 2 * nums[j] can overflow a 32-bit integer, so it must be computed
    with a wider type.

    Constraints:
    1 <= nums.length <= 5 * 10^4
    -2^31 <= nums[i] <= 2^31 - 1

    Input:  nums = [1, 3, 2, 3, 1]
    Output: 2
    Explanation: the pairs are (1, 4) -> 3 > 2 * 1 and (3, 4) -> 3 > 2 * 1.

    Input:  nums = [2, 4, 3, 5, 1]
    Output: 3
    Explanation: the pairs are (1, 4) -> 4 > 2, (2, 4) -> 3 > 2 and (3, 4) -> 5 > 2.

    Input:  nums = [1]
    Output: 0

    Input:  nums = [5, 4, 3, 2, 1]
    Output: 4
    Explanation: 5 > 2 * 2, 5 > 2 * 1, 4 > 2 * 1 and 3 > 2 * 1.

    Input:  nums = [-5, -5]
    Output: 1
    Explanation: -5 > 2 * (-5) = -10.

    Input:  nums = [2147483647, 2147483647, 2147483647]
    Output: 0
    Explanation: 2 * 2147483647 does not fit in an int, but it is still larger.
*/

#include <iostream>
#include <vector>
using namespace std;

// Both halves are sorted here, so one pointer sweep counts the pairs before merging
long long countPairs(const vector<int>& nums, int low, int mid, int high) {
    long long count = 0;
    int right = mid + 1;

    for (int i = low; i <= mid; i++) {
        while (right <= high && (long long)nums[i] > 2LL * nums[right]) right++;
        count += right - (mid + 1);
    }
    return count;
}

void merge(vector<int>& nums, int low, int mid, int high) {
    vector<int> temp;
    int left = low, right = mid + 1;

    while (left <= mid && right <= high) {
        if (nums[left] <= nums[right]) temp.push_back(nums[left++]);
        else temp.push_back(nums[right++]);
    }
    while (left <= mid) temp.push_back(nums[left++]);
    while (right <= high) temp.push_back(nums[right++]);

    for (int i = low; i <= high; i++) nums[i] = temp[i - low];
}

// Merge sort that counts reverse pairs between the two halves: O(n log n)
long long reversePairs(vector<int>& nums, int low, int high) {
    if (low >= high) return 0;

    int mid = low + (high - low) / 2;
    long long count = reversePairs(nums, low, mid) + reversePairs(nums, mid + 1, high);
    count += countPairs(nums, low, mid, high);
    merge(nums, low, mid, high);
    return count;
}

int main() {
    vector<vector<int>> tests = {
        {1, 3, 2, 3, 1},
        {2, 4, 3, 5, 1},
        {1},
        {5, 4, 3, 2, 1},
        {-5, -5},
        {2147483647, 2147483647, 2147483647}
    };

    for (vector<int>& nums : tests) {
        cout << reversePairs(nums, 0, nums.size() - 1) << endl;
    }
    return 0;
}
