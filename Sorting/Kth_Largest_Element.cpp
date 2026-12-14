/*
    Kth Largest Element in an Array (LeetCode 215)

    Return the kth largest element in the array (in sorted order, not the kth
    distinct element).

    Input:  nums = [3, 2, 1, 5, 6, 4], k = 2
    Output: 5

    Input:  nums = [3, 2, 3, 1, 2, 4, 5, 5, 6], k = 4
    Output: 4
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
    vector<int> a = {3, 2, 1, 5, 6, 4};
    vector<int> b = {3, 2, 3, 1, 2, 4, 5, 5, 6};

    cout << kthLargestHeap(a, 2) << " " << kthLargestQuickselect(a, 2) << endl;
    cout << kthLargestHeap(b, 4) << " " << kthLargestQuickselect(b, 4) << endl;
    return 0;
}
