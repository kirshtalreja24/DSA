/*
    Longest Consecutive Sequence (LeetCode 128)

    Given an unsorted array, return the length of the longest sequence of
    consecutive integers, in O(n) time.

    Input:  nums = [100, 4, 200, 1, 3, 2]
    Output: 4
    (the sequence 1, 2, 3, 4)
*/

#include <iostream>
#include <vector>
#include <unordered_set>
#include <algorithm>
using namespace std;

// Only start counting from a number whose predecessor is missing, so every number is visited a constant number of times
int longestConsecutive(const vector<int>& nums) {
    unordered_set<int> values(nums.begin(), nums.end());
    int best = 0;

    for (int x : values) {
        if (values.count(x - 1)) continue;

        int length = 1;
        while (values.count(x + length)) length++;
        best = max(best, length);
    }
    return best;
}

int main() {
    cout << longestConsecutive({100, 4, 200, 1, 3, 2}) << endl;
    return 0;
}
