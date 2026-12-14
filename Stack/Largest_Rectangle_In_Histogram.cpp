/*
    Largest Rectangle in Histogram (LeetCode 84)

    heights[i] is the height of a bar of width 1. Return the area of the largest
    rectangle that fits inside the histogram.

    Input:  heights = [2, 1, 5, 6, 2, 3]
    Output: 10
    (bars 5 and 6, height 5, width 2)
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
    return 0;
}
