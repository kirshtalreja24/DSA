/*
    4Sum II (LeetCode 454)

    Given four arrays of length n, return the number of tuples (i, j, k, l) such
    that nums1[i] + nums2[j] + nums3[k] + nums4[l] == 0.

    Input:  nums1 = [1, 2], nums2 = [-2, -1], nums3 = [-1, 2], nums4 = [0, 2]
    Output: 2
*/

#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

// Count every sum of a pair from the first two arrays, then look up the negated pair sums of the last two: O(n^2)
int fourSumCount(const vector<int>& a, const vector<int>& b, const vector<int>& c, const vector<int>& d) {
    unordered_map<int, int> pairSums;
    for (int x : a) {
        for (int y : b) {
            pairSums[x + y]++;
        }
    }

    int count = 0;
    for (int x : c) {
        for (int y : d) {
            auto it = pairSums.find(-(x + y));
            if (it != pairSums.end()) count += it->second;
        }
    }
    return count;
}

int main() {
    cout << fourSumCount({1, 2}, {-2, -1}, {-1, 2}, {0, 2}) << endl;
    return 0;
}
