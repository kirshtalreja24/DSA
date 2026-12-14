/*
    Longest Subarray with Sum K (GeeksforGeeks)

    Given an array arr[] containing integers and an integer k, find the length
    of the longest subarray where the sum of its elements is equal to k.
    A subarray is a contiguous part of the array. The array can contain
    negative numbers and zeros. If there is no subarray with sum equal to k,
    return 0.

    Constraints:
        1 <= arr.size() <= 10^5
        -10^4 <= arr[i] <= 10^4
        -10^9 <= k <= 10^9

    Input:  arr = [10, 5, 2, 7, 1, -10], k = 15
    Output: 6
    Explanation: the whole array sums to 15.

    Input:  arr = [-1, 2, 3], k = 6
    Output: 0
    Explanation: no subarray sums to 6.

    Input:  arr = [-5, 8, -14, 2, 4, 12], k = -5
    Output: 5
    Explanation: [-5, 8, -14, 2, 4] sums to -5.

    Input:  arr = [1, -1, 1, -1], k = 0
    Output: 4

    Input:  arr = [5], k = 5
    Output: 1

    Input:  arr = [2, 2, 2, 2], k = 4
    Output: 2
*/

#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
using namespace std;

// Stores the first index of each prefix sum; a subarray ending at i sums to k
// when (prefix - k) appeared before. Keeping the first index makes it the longest: O(n)
int longestSubarrayWithSumK(const vector<int>& arr, int k) {
    unordered_map<long long, int> firstIndex;
    firstIndex[0] = -1;

    long long prefix = 0;
    int best = 0;
    for (int i = 0; i < (int)arr.size(); i++) {
        prefix += arr[i];
        if (firstIndex.count(prefix - k)) {
            best = max(best, i - firstIndex[prefix - k]);
        }
        if (!firstIndex.count(prefix)) {
            firstIndex[prefix] = i;
        }
    }
    return best;
}

int main() {
    cout << longestSubarrayWithSumK({10, 5, 2, 7, 1, -10}, 15) << endl;
    cout << longestSubarrayWithSumK({-1, 2, 3}, 6) << endl;
    cout << longestSubarrayWithSumK({-5, 8, -14, 2, 4, 12}, -5) << endl;
    cout << longestSubarrayWithSumK({1, -1, 1, -1}, 0) << endl;
    cout << longestSubarrayWithSumK({5}, 5) << endl;
    cout << longestSubarrayWithSumK({2, 2, 2, 2}, 4) << endl;
    return 0;
}
