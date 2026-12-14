/*
    Container With Most Water (LeetCode 11)

    height[i] is the height of a vertical line at position i. Pick two lines that,
    together with the x-axis, hold the most water. Return that maximum area.

    Input:  height = [1, 8, 6, 2, 5, 4, 8, 3, 7]
    Output: 49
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
    vector<int> height = {1, 8, 6, 2, 5, 4, 8, 3, 7};
    cout << maxArea(height) << endl;
    return 0;
}
