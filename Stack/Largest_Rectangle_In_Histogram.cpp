/*
    Largest Rectangle in Histogram (LeetCode 84)

    Given an array of integers heights representing the histogram's bar heights,
    where the width of each bar is 1, return the area of the largest rectangle
    in the histogram.

    The rectangle must be made of consecutive bars, and its height is limited by
    the shortest bar it covers.

    Constraints:
    - 1 <= heights.length <= 10^5
    - 0 <= heights[i] <= 10^4

    Input:  heights = [2, 1, 5, 6, 2, 3]
    Output: 10
    Explanation: Bars 5 and 6, height 5, width 2.

    Input:  heights = [2, 4]
    Output: 4
    Explanation: Either the single bar 4, or both bars at height 2.

    Input:  heights = [7]
    Output: 7
    Explanation: A single bar is the whole rectangle.

    Input:  heights = [1, 2, 3, 4, 5]
    Output: 9
    Explanation: Bars 3, 4 and 5, height 3, width 3.

    Input:  heights = [5, 4, 3, 2, 1]
    Output: 9
    Explanation: Bars 5, 4 and 3, height 3, width 3.

    Input:  heights = [0, 0]
    Output: 0
    Explanation: All bars have height 0, so no rectangle has area.
*/

#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>
using namespace std;

// Monotonic stack of increasing heights: when a lower bar arrives, each popped bar
// can extend from the new stack top + 1 up to the current index - 1: O(n)
int largestRectangleArea(const vector<int>& heights) {
    stack<int> st;
    int n = heights.size();
    int best = 0;

    for (int i = 0; i <= n; i++) {
        int h = (i == n) ? 0 : heights[i];
        while (!st.empty() && heights[st.top()] > h) {
            int height = heights[st.top()];
            st.pop();
            int left = st.empty() ? -1 : st.top();
            best = max(best, height * (i - left - 1));
        }
        st.push(i);
    }
    return best;
}

int main() {
    cout << largestRectangleArea({2, 1, 5, 6, 2, 3}) << endl;
    cout << largestRectangleArea({2, 4}) << endl;
    cout << largestRectangleArea({7}) << endl;
    cout << largestRectangleArea({1, 2, 3, 4, 5}) << endl;
    cout << largestRectangleArea({5, 4, 3, 2, 1}) << endl;
    cout << largestRectangleArea({0, 0}) << endl;
    return 0;
}
