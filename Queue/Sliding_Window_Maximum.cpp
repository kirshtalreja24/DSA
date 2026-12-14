/*
    Sliding Window Maximum (LeetCode 239)

    You are given an array of integers nums, and there is a sliding window of
    size k which moves from the very left of the array to the very right. You
    can only see the k numbers in the window. Each time the sliding window
    moves right by one position. Return the maximum of each window position,
    in order (n - k + 1 values in total).

    Constraints:
    - 1 <= nums.length <= 10^5
    - -10^4 <= nums[i] <= 10^4
    - 1 <= k <= nums.length

    Input:  nums = [1, 3, -1, -3, 5, 3, 6, 7], k = 3
    Output: 3 3 5 5 6 7
    Explanation: windows are [1 3 -1], [3 -1 -3], [-1 -3 5], [-3 5 3],
                 [5 3 6], [3 6 7].

    Input:  nums = [1], k = 1
    Output: 1

    Input:  nums = [4, -2, 7], k = 1
    Output: 4 -2 7
    Explanation: with k = 1 every element is its own window.

    Input:  nums = [9, 10, 9, -7, -4, -8, 2, -6], k = 8
    Output: 10
    Explanation: k = n, so the only window is the whole array.

    Input:  nums = [9, 8, 7, 6, 5], k = 2
    Output: 9 8 7 6

    Input:  nums = [7, 7, 7, 7], k = 3
    Output: 7 7
*/

#include <iostream>
#include <vector>
#include <deque>
using namespace std;

// Deque of indices with decreasing values: the front is always the window maximum.
// Smaller values at the back can never be a maximum again once a bigger value arrives: O(n)
vector<int> maxSlidingWindow(const vector<int>& nums, int k) {
    deque<int> dq;
    vector<int> result;

    for (int i = 0; i < (int)nums.size(); i++) {
        if (!dq.empty() && dq.front() <= i - k) dq.pop_front();
        while (!dq.empty() && nums[dq.back()] <= nums[i]) dq.pop_back();
        dq.push_back(i);

        if (i >= k - 1) result.push_back(nums[dq.front()]);
    }
    return result;
}

int main() {
    for (int x : maxSlidingWindow({1, 3, -1, -3, 5, 3, 6, 7}, 3)) cout << x << " ";
    cout << endl;
    for (int x : maxSlidingWindow({1}, 1)) cout << x << " ";
    cout << endl;
    for (int x : maxSlidingWindow({4, -2, 7}, 1)) cout << x << " ";
    cout << endl;
    for (int x : maxSlidingWindow({9, 10, 9, -7, -4, -8, 2, -6}, 8)) cout << x << " ";
    cout << endl;
    for (int x : maxSlidingWindow({9, 8, 7, 6, 5}, 2)) cout << x << " ";
    cout << endl;
    for (int x : maxSlidingWindow({7, 7, 7, 7}, 3)) cout << x << " ";
    cout << endl;
    return 0;
}
