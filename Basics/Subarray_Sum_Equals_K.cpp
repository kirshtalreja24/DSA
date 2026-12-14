/*
    Subarray Sum Equals K (LeetCode 560)

    Return the number of contiguous subarrays whose sum equals k.

    Input:  nums = [1, 2, 3], k = 3
    Output: 2
    (the subarrays [1, 2] and [3])
*/

#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

// A subarray ending at i sums to k when some earlier prefix sum equals (prefix - k): O(n)
int subarraySum(const vector<int>& nums, int k) {
    unordered_map<int, int> prefixCount;
    prefixCount[0] = 1;

    int prefix = 0;
    int count = 0;
    for (int x : nums) {
        prefix += x;
        if (prefixCount.count(prefix - k)) {
            count += prefixCount[prefix - k];
        }
        prefixCount[prefix]++;
    }
    return count;
}

int main() {
    vector<int> nums = {1, 2, 3};
    cout << subarraySum(nums, 3) << endl;
    return 0;
}
