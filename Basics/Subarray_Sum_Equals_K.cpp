/*
    Subarray Sum Equals K (LeetCode 560)

    Given an array of integers nums and an integer k, return the total number
    of subarrays whose sum equals k.

    A subarray is a contiguous, non-empty sequence of elements within the
    array. Subarrays that start or end at different positions are counted
    separately, even if they contain the same values. The array may contain
    negative numbers and zeros.

    Constraints:
        1 <= nums.length <= 2 * 10^4
        -1000 <= nums[i] <= 1000
        -10^7 <= k <= 10^7

    Input:  nums = [1, 1, 1], k = 2
    Output: 2
    Explanation: [1, 1] starting at index 0 and [1, 1] starting at index 1.

    Input:  nums = [1, 2, 3], k = 3
    Output: 2
    Explanation: the subarrays [1, 2] and [3].

    Input:  nums = [1, -1, 0], k = 0
    Output: 3
    Explanation: [1, -1], [0] and [1, -1, 0].

    Input:  nums = [0, 0, 0], k = 0
    Output: 6
    Explanation: every one of the 6 subarrays sums to 0.

    Input:  nums = [5], k = 3
    Output: 0

    Input:  nums = [3, 4, 7, 2, -3, 1, 4, 2], k = 7
    Output: 4
    Explanation: [3, 4], [7], [7, 2, -3, 1] and [1, 4, 2].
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
    vector<int> ks = {2, 3, 0, 0, 3, 7};
    vector<vector<int>> tests = {
        {1, 1, 1},
        {1, 2, 3},
        {1, -1, 0},
        {0, 0, 0},
        {5},
        {3, 4, 7, 2, -3, 1, 4, 2}
    };

    for (int i = 0; i < (int)tests.size(); i++) {
        cout << subarraySum(tests[i], ks[i]) << endl;
    }
    return 0;
}
