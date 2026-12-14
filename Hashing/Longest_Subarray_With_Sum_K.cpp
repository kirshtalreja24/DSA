/*
    Longest Subarray with Sum K (GeeksforGeeks)

    Return the length of the longest contiguous subarray whose sum equals k.
    The array can contain negative numbers.

    Input:  arr = [10, 5, 2, 7, 1, -10], k = 15
    Output: 6
    (the whole array sums to 15)

    Input:  arr = [-1, 2, 3], k = 6
    Output: 0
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
    return 0;
}
