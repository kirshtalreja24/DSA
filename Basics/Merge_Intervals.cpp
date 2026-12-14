/*
    Merge Intervals (LeetCode 56)

    Merge all overlapping intervals and return the non-overlapping intervals
    that cover all the input.

    Input:  intervals = [[1, 3], [2, 6], [8, 10], [15, 18]]
    Output: [[1, 6], [8, 10], [15, 18]]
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
    vector<vector<int>> intervals = {{1, 3}, {2, 6}, {8, 10}, {15, 18}};

    for (auto& in : merge(intervals)) {
        cout << "[" << in[0] << ", " << in[1] << "] ";
    }
    cout << endl;
    return 0;
}
