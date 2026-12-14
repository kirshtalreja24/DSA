/*
    Kth Largest Element in an Array (LeetCode 215)

    Given an integer array nums and an integer k, return the kth largest element
    in the array.

    Note that it is the kth largest element in sorted order, not the kth
    distinct element. Duplicates count as separate elements.

    Can you solve it without sorting?

    Constraints:
    1 <= k <= nums.length <= 10^5
    -10^4 <= nums[i] <= 10^4

    Input:  nums = [3, 2, 1, 5, 6, 4], k = 2
    Output: 5

    Input:  nums = [3, 2, 3, 1, 2, 4, 5, 5, 6], k = 4
    Output: 4
    Explanation: sorted descending it is [6, 5, 5, 4, ...], so the 4th is 4.

    Input:  nums = [1], k = 1
    Output: 1

    Input:  nums = [7, 7, 7, 7], k = 2
    Output: 7

    Input:  nums = [-1, -5, -3], k = 3
    Output: -5
    Explanation: with k = n the answer is the smallest element.

    Input:  nums = [5, 4, 3, 2, 1], k = 5
    Output: 1
*/

#include <iostream>
#include <vector>
#include <queue>
#include <cstdlib>
using namespace std;

// Min heap of size k: its top is the kth largest seen so far: O(n log k)
int kthLargestHeap(const vector<int>& nums, int k) {
    priority_queue<int, vector<int>, greater<int>> minHeap;

    for (int x : nums) {
        minHeap.push(x);
        if ((int)minHeap.size() > k) minHeap.pop();
    }
    return minHeap.top();
}

// Lomuto partition around a random pivot; larger elements go to the left
int partition(vector<int>& nums, int low, int high) {
    swap(nums[low + rand() % (high - low + 1)], nums[high]);
    int pivot = nums[high];
    int i = low;

    for (int j = low; j < high; j++) {
        if (nums[j] > pivot) {
            swap(nums[i++], nums[j]);
        }
    }
    swap(nums[i], nums[high]);
    return i;
}

// Quickselect: partition, then continue only in the side that holds index k-1: O(n) on average
int kthLargestQuickselect(vector<int> nums, int k) {
    int low = 0, high = nums.size() - 1;

    while (true) {
        int p = partition(nums, low, high);
        if (p == k - 1) return nums[p];
        if (p < k - 1) low = p + 1;
        else high = p - 1;
    }
}

int main() {
    vector<pair<vector<int>, int>> tests = {
        {{3, 2, 1, 5, 6, 4}, 2},
        {{3, 2, 3, 1, 2, 4, 5, 5, 6}, 4},
        {{1}, 1},
        {{7, 7, 7, 7}, 2},
        {{-1, -5, -3}, 3},
        {{5, 4, 3, 2, 1}, 5}
    };

    for (const auto& t : tests) {
        int ans = kthLargestHeap(t.first, t.second);
        if (ans != kthLargestQuickselect(t.first, t.second)) cout << "mismatch ";
        cout << ans << endl;
    }
    return 0;
}
