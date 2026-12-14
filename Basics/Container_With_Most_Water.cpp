/*
    Container With Most Water (LeetCode 11)

    You are given an integer array height of length n. There are n vertical
    lines drawn such that the two endpoints of the i-th line are (i, 0) and
    (i, height[i]).

    Find two lines that, together with the x-axis, form a container that holds
    the most water. The amount of water is the distance between the two lines
    multiplied by the height of the shorter line.

    Return the maximum amount of water a container can store.
    Note that you may not slant the container.

    Constraints:
        n == height.length
        2 <= n <= 10^5
        0 <= height[i] <= 10^4

    Input:  height = [1, 8, 6, 2, 5, 4, 8, 3, 7]
    Output: 49
    Explanation: the lines at index 1 (height 8) and index 8 (height 7) give 7 * 7 = 49.

    Input:  height = [1, 1]
    Output: 1

    Input:  height = [0, 0]
    Output: 0
    Explanation: both lines have height 0, so nothing can be held.

    Input:  height = [4, 3, 2, 1, 4]
    Output: 16
    Explanation: the two outer lines of height 4 are 4 apart: 4 * 4 = 16.

    Input:  height = [1, 2, 4, 3]
    Output: 4
    Explanation: the lines at index 1 (height 2) and index 3 (height 3) give 2 * 2 = 4.

    Input:  height = [10000, 1, 1, 10000]
    Output: 30000
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Two pointers: always move the shorter line, since it limits the area: O(n)
int maxArea(const vector<int>& height) {
    int left = 0, right = height.size() - 1;
    int best = 0;

    while (left < right) {
        int area = min(height[left], height[right]) * (right - left);
        best = max(best, area);

        if (height[left] < height[right]) {
            left++;
        } else {
            right--;
        }
    }
    return best;
}

int main() {
    vector<vector<int>> tests = {
        {1, 8, 6, 2, 5, 4, 8, 3, 7},
        {1, 1},
        {0, 0},
        {4, 3, 2, 1, 4},
        {1, 2, 4, 3},
        {10000, 1, 1, 10000}
    };

    for (auto& height : tests) {
        cout << maxArea(height) << endl;
    }
    return 0;
}
