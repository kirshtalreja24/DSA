/*
    Reverse Pairs (LeetCode 493)

    Count the pairs (i, j) with i < j and nums[i] > 2 * nums[j].

    Input:  nums = [1, 3, 2, 3, 1]
    Output: 2

    Input:  nums = [2, 4, 3, 5, 1]
    Output: 3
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
    vector<int> a = {1, 3, 2, 3, 1};
    vector<int> b = {2, 4, 3, 5, 1};

    cout << reversePairs(a, 0, a.size() - 1) << endl;
    cout << reversePairs(b, 0, b.size() - 1) << endl;
    return 0;
}
