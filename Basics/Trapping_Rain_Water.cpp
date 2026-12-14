/*
    Trapping Rain Water (LeetCode 42)

    height[i] is the height of a bar of width 1. Compute how much water is
    trapped between the bars after raining.

    Input:  height = [0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1]
    Output: 6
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
    vector<int> height = {0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1};
    cout << trap(height) << endl;
    return 0;
}
