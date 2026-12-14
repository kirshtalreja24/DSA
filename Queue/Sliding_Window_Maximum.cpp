/*
    Sliding Window Maximum (LeetCode 239)

    A window of size k slides from left to right over the array. Return the
    maximum of each window position.

    Input:  nums = [1, 3, -1, -3, 5, 3, 6, 7], k = 3
    Output: [3, 3, 5, 5, 6, 7]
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
    return 0;
}
