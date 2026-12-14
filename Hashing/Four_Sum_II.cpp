/*
    4Sum II (LeetCode 454)

    Given four integer arrays nums1, nums2, nums3 and nums4, all of length n,
    return the number of tuples (i, j, k, l) such that:
        0 <= i, j, k, l < n
        nums1[i] + nums2[j] + nums3[k] + nums4[l] == 0
    Tuples are counted by index, so equal values at different indices count separately.

    Constraints:
        n == nums1.length == nums2.length == nums3.length == nums4.length
        1 <= n <= 200
        -2^28 <= nums1[i], nums2[i], nums3[i], nums4[i] <= 2^28

    Input:  nums1 = [1, 2], nums2 = [-2, -1], nums3 = [-1, 2], nums4 = [0, 2]
    Output: 2
    Explanation: (0, 0, 0, 1) gives 1 + (-2) + (-1) + 2 = 0 and
                 (1, 1, 0, 0) gives 2 + (-1) + (-1) + 0 = 0.

    Input:  nums1 = [0], nums2 = [0], nums3 = [0], nums4 = [0]
    Output: 1

    Input:  nums1 = [1], nums2 = [1], nums3 = [1], nums4 = [1]
    Output: 0
    Explanation: the only tuple sums to 4.

    Input:  nums1 = [0, 0], nums2 = [0, 0], nums3 = [0, 0], nums4 = [0, 0]
    Output: 16
    Explanation: all 2^4 tuples sum to 0.

    Input:  nums1 = [-1, -1], nums2 = [-1, 1], nums3 = [-1, 1], nums4 = [1, -1]
    Output: 6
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
    cout << fourSumCount({0}, {0}, {0}, {0}) << endl;
    cout << fourSumCount({1}, {1}, {1}, {1}) << endl;
    cout << fourSumCount({0, 0}, {0, 0}, {0, 0}, {0, 0}) << endl;
    cout << fourSumCount({-1, -1}, {-1, 1}, {-1, 1}, {1, -1}) << endl;
    return 0;
}
