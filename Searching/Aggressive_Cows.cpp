/*
    Aggressive Cows (SPOJ AGGRCOW)

    There are n stalls at given positions and c cows. Place the cows in stalls so
    that the minimum distance between any two cows is as large as possible.
    Return that largest minimum distance.

    Input:  stalls = [1, 2, 8, 4, 9], cows = 3
    Output: 3
    (cows at positions 1, 4 and 8, or 1, 4 and 9)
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
    return 0;
}
