/*
    First Negative Integer in Every Window of Size K (GeeksforGeeks)

    For every window of size k, print the first negative number in it, or 0 if
    the window has no negative number.

    Input:  arr = [-8, 2, 3, -6, 10], k = 2
    Output: -8 0 -6 -6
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
    return 0;
}
