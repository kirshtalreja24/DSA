/*
    Aggressive Cows (SPOJ AGGRCOW)

    Farmer John has built a new long barn with n stalls. The stalls are located
    along a straight line at positions x1, x2, ..., xn. He has c cows, and the cows
    become aggressive towards each other once they are put into the stalls. To keep
    them from hurting each other, he wants to assign the cows to stalls so that the
    minimum distance between any two of them is as large as possible.

    Place all c cows (at most one cow per stall) and return the largest possible
    value of the minimum distance between any two cows.

    Constraints:
    2 <= n <= 100000
    0 <= xi <= 1000000000
    2 <= c <= n

    Input:  stalls = [1, 2, 8, 4, 9], cows = 3
    Output: 3
    Explanation: cows at positions 1, 4 and 8 (or 1, 4 and 9).

    Input:  stalls = [10, 1, 2, 7, 5], cows = 3
    Output: 4
    Explanation: cows at positions 1, 5 and 10.

    Input:  stalls = [2, 12, 11, 3, 26, 7], cows = 5
    Output: 1
    Explanation: five cows in six stalls force two of them into stalls 2 and 3 or 11 and 12.

    Input:  stalls = [0, 1000000000], cows = 2
    Output: 1000000000

    Input:  stalls = [1, 2, 3, 4, 5], cows = 5
    Output: 1
    Explanation: every stall gets a cow.
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Greedily places cows left to right, keeping each one at least dist from the last
bool canPlace(const vector<int>& stalls, int cows, int dist) {
    int placed = 1;
    int last = stalls[0];

    for (int i = 1; i < (int)stalls.size(); i++) {
        if (stalls[i] - last >= dist) {
            placed++;
            last = stalls[i];
            if (placed == cows) return true;
        }
    }
    return placed >= cows;
}

// Binary search on the answer: if a distance works, every smaller distance also works
int aggressiveCows(vector<int> stalls, int cows) {
    sort(stalls.begin(), stalls.end());
    int low = 1, high = stalls.back() - stalls.front();
    int ans = 0;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (canPlace(stalls, cows, mid)) {
            ans = mid;
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return ans;
}

int main() {
    cout << aggressiveCows({1, 2, 8, 4, 9}, 3) << endl;
    cout << aggressiveCows({10, 1, 2, 7, 5}, 3) << endl;
    cout << aggressiveCows({2, 12, 11, 3, 26, 7}, 5) << endl;
    cout << aggressiveCows({0, 1000000000}, 2) << endl;
    cout << aggressiveCows({1, 2, 3, 4, 5}, 5) << endl;
    return 0;
}
