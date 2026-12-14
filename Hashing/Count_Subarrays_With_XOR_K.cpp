/*
    Count Subarrays with XOR K (InterviewBit)

    Given an array of integers arr and an integer k, find the total number of
    subarrays whose bitwise XOR of all elements equals k. A subarray is a
    contiguous, non-empty part of the array.

    Constraints:
        1 <= arr.length <= 10^5
        1 <= arr[i], k <= 10^9

    Input:  arr = [4, 2, 2, 6, 4], k = 6
    Output: 4
    Explanation: [4, 2], [4, 2, 2, 6, 4], [2, 2, 6] and [6] have XOR 6.

    Input:  arr = [5, 6, 7, 8, 9], k = 5
    Output: 2
    Explanation: [5] and [5, 6, 7, 8, 9] have XOR 5.

    Input:  arr = [3], k = 3
    Output: 1

    Input:  arr = [1, 1, 1, 1], k = 1
    Output: 6
    Explanation: every odd-length subarray has XOR 1 (four of length 1, two of length 3).

    Input:  arr = [1, 2, 4], k = 8
    Output: 0
    Explanation: no subarray has XOR 8.
*/

#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

// prefix ^ earlierPrefix = k means earlierPrefix = prefix ^ k, so count earlier prefixes with that value: O(n)
long long countSubarraysWithXor(const vector<int>& arr, int k) {
    unordered_map<int, int> prefixCount;
    prefixCount[0] = 1;

    int prefix = 0;
    long long count = 0;
    for (int x : arr) {
        prefix ^= x;
        if (prefixCount.count(prefix ^ k)) {
            count += prefixCount[prefix ^ k];
        }
        prefixCount[prefix]++;
    }
    return count;
}

int main() {
    cout << countSubarraysWithXor({4, 2, 2, 6, 4}, 6) << endl;
    cout << countSubarraysWithXor({5, 6, 7, 8, 9}, 5) << endl;
    cout << countSubarraysWithXor({3}, 3) << endl;
    cout << countSubarraysWithXor({1, 1, 1, 1}, 1) << endl;
    cout << countSubarraysWithXor({1, 2, 4}, 8) << endl;
    return 0;
}
