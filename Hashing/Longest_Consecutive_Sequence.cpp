/*
    Longest Consecutive Sequence (LeetCode 128)

    Given an unsorted array of integers nums, return the length of the longest
    consecutive elements sequence. The elements do not have to be next to each
    other in the array, and duplicate values count only once.

    You must write an algorithm that runs in O(n) time.

    Constraints:
        0 <= nums.length <= 10^5
        -10^9 <= nums[i] <= 10^9

    Input:  nums = [100, 4, 200, 1, 3, 2]
    Output: 4
    Explanation: the longest sequence is 1, 2, 3, 4.

    Input:  nums = [0, 3, 7, 2, 5, 8, 4, 6, 0, 1]
    Output: 9
    Explanation: the sequence 0, 1, 2, ..., 8.

    Input:  nums = [1, 0, 1, 2]
    Output: 3
    Explanation: the duplicate 1 is counted once, giving 0, 1, 2.

    Input:  nums = []
    Output: 0

    Input:  nums = [-3, -1, -2, 5]
    Output: 3
    Explanation: the sequence -3, -2, -1.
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
    cout << longestConsecutive({0, 3, 7, 2, 5, 8, 4, 6, 0, 1}) << endl;
    cout << longestConsecutive({1, 0, 1, 2}) << endl;
    cout << longestConsecutive({}) << endl;
    cout << longestConsecutive({-3, -1, -2, 5}) << endl;
    return 0;
}
