/*
    Merge Intervals (LeetCode 56)

    Given an array of intervals where intervals[i] = [start_i, end_i], merge all
    overlapping intervals and return an array of the non-overlapping intervals
    that cover all the intervals in the input.

    Two intervals overlap when one starts at or before the point where the other
    ends, so intervals that only touch (like [1, 4] and [4, 5]) are merged too.
    The input is not necessarily sorted. The answer here is listed in increasing
    order of start.

    Constraints:
        1 <= intervals.length <= 10^4
        intervals[i].length == 2
        0 <= start_i <= end_i <= 10^4

    Input:  intervals = [[1, 3], [2, 6], [8, 10], [15, 18]]
    Output: [[1, 6], [8, 10], [15, 18]]
    Explanation: [1, 3] and [2, 6] overlap, so they become [1, 6].

    Input:  intervals = [[1, 4], [4, 5]]
    Output: [[1, 5]]
    Explanation: the intervals touch at 4, which counts as overlapping.

    Input:  intervals = [[4, 7], [1, 4]]
    Output: [[1, 7]]
    Explanation: the input is unsorted; after sorting, [1, 4] and [4, 7] merge.

    Input:  intervals = [[5, 5]]
    Output: [[5, 5]]

    Input:  intervals = [[1, 10], [2, 3], [4, 5]]
    Output: [[1, 10]]
    Explanation: [1, 10] fully contains the other two intervals.

    Input:  intervals = [[6, 8], [1, 2], [3, 4]]
    Output: [[1, 2], [3, 4], [6, 8]]
    Explanation: nothing overlaps, so the intervals are only sorted.
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Sort by start, then extend the last merged interval while the next one overlaps: O(n log n)
vector<vector<int>> merge(vector<vector<int>> intervals) {
    sort(intervals.begin(), intervals.end());
    vector<vector<int>> merged;

    for (auto& in : intervals) {
        if (merged.empty() || merged.back()[1] < in[0]) {
            merged.push_back(in);
        } else {
            merged.back()[1] = max(merged.back()[1], in[1]);
        }
    }
    return merged;
}

int main() {
    vector<vector<vector<int>>> tests = {
        {{1, 3}, {2, 6}, {8, 10}, {15, 18}},
        {{1, 4}, {4, 5}},
        {{4, 7}, {1, 4}},
        {{5, 5}},
        {{1, 10}, {2, 3}, {4, 5}},
        {{6, 8}, {1, 2}, {3, 4}}
    };

    for (auto& intervals : tests) {
        vector<vector<int>> merged = merge(intervals);
        cout << "[";
        for (int i = 0; i < (int)merged.size(); i++) {
            if (i > 0) cout << ", ";
            cout << "[" << merged[i][0] << ", " << merged[i][1] << "]";
        }
        cout << "]" << endl;
    }
    return 0;
}
