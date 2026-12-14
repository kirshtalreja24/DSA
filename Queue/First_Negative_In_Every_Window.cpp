/*
    First Negative Integer in Every Window of Size K (GeeksforGeeks)

    Given an array arr[] and a positive integer k, find the first negative
    integer in each and every window (contiguous subarray) of size k, moving
    from left to right. If a window does not contain a negative integer, use 0
    for that window. There are n - k + 1 windows, so the answer has n - k + 1
    values, in window order.

    Constraints:
    - 1 <= arr.size() <= 10^6
    - -10^5 <= arr[i] <= 10^5
    - 1 <= k <= arr.size()

    Input:  arr = [-8, 2, 3, -6, 10], k = 2
    Output: -8 0 -6 -6
    Explanation: windows are [-8, 2], [2, 3], [3, -6], [-6, 10].

    Input:  arr = [12, -1, -7, 8, -15, 30, 16, 28], k = 3
    Output: -1 -1 -7 -15 -15 0

    Input:  arr = [-3, 4, -5], k = 1
    Output: -3 0 -5
    Explanation: with k = 1 every window is a single element.

    Input:  arr = [1, 2, 3, 4, 5], k = 2
    Output: 0 0 0 0
    Explanation: no window contains a negative number.

    Input:  arr = [5, -2, -9, 1], k = 4
    Output: -2
    Explanation: k = n, so the whole array is the only window.
*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

// Queue of indices of negative numbers in the current window, in order of appearance: O(n)
vector<int> firstNegativeInWindow(const vector<int>& arr, int k) {
    queue<int> negatives;
    vector<int> result;

    for (int i = 0; i < (int)arr.size(); i++) {
        if (arr[i] < 0) negatives.push(i);
        if (!negatives.empty() && negatives.front() <= i - k) negatives.pop();

        if (i >= k - 1) {
            result.push_back(negatives.empty() ? 0 : arr[negatives.front()]);
        }
    }
    return result;
}

int main() {
    for (int x : firstNegativeInWindow({-8, 2, 3, -6, 10}, 2)) cout << x << " ";
    cout << endl;
    for (int x : firstNegativeInWindow({12, -1, -7, 8, -15, 30, 16, 28}, 3)) cout << x << " ";
    cout << endl;
    for (int x : firstNegativeInWindow({-3, 4, -5}, 1)) cout << x << " ";
    cout << endl;
    for (int x : firstNegativeInWindow({1, 2, 3, 4, 5}, 2)) cout << x << " ";
    cout << endl;
    for (int x : firstNegativeInWindow({5, -2, -9, 1}, 4)) cout << x << " ";
    cout << endl;
    return 0;
}
