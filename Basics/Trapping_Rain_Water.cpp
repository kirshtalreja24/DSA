/*
    Trapping Rain Water (LeetCode 42)

    Given n non-negative integers representing an elevation map where the width
    of each bar is 1, compute how much water it can trap after raining.

    The water above a bar is limited by the tallest bar on its left and the
    tallest bar on its right: it fills up to the smaller of the two, minus the
    height of the bar itself. Water can never be held above the first or the
    last bar, because it would spill over the edge.

    Constraints:
        n == height.length
        1 <= n <= 2 * 10^4
        0 <= height[i] <= 10^5

    Input:  height = [0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1]
    Output: 6
    Explanation: 1 unit above index 2, 1 + 2 + 1 units above indexes 4 to 6, and 1 unit above index 9.

    Input:  height = [4, 2, 0, 3, 2, 5]
    Output: 9

    Input:  height = [5]
    Output: 0
    Explanation: a single bar cannot hold water.

    Input:  height = [1, 2, 3, 4]
    Output: 0
    Explanation: the heights only rise, so every unit of water would spill to the left.

    Input:  height = [3, 0, 3]
    Output: 3

    Input:  height = [100000, 0, 100000]
    Output: 100000
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Two pointers: the side with the smaller max decides the water level at that side: O(n), O(1) space
int trap(const vector<int>& height) {
    int left = 0, right = height.size() - 1;
    int leftMax = 0, rightMax = 0;
    int water = 0;

    while (left < right) {
        if (height[left] < height[right]) {
            leftMax = max(leftMax, height[left]);
            water += leftMax - height[left];
            left++;
        } else {
            rightMax = max(rightMax, height[right]);
            water += rightMax - height[right];
            right--;
        }
    }
    return water;
}

int main() {
    vector<vector<int>> tests = {
        {0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1},
        {4, 2, 0, 3, 2, 5},
        {5},
        {1, 2, 3, 4},
        {3, 0, 3},
        {100000, 0, 100000}
    };

    for (auto& height : tests) {
        cout << trap(height) << endl;
    }
    return 0;
}
