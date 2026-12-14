/*
    Koko Eating Bananas (LeetCode 875)

    There are piles of bananas, and Koko has h hours. Each hour she picks one pile
    and eats k bananas from it (or the whole pile if it has fewer). Return the
    minimum integer speed k that lets her finish all piles within h hours.

    Input:  piles = [3, 6, 7, 11], h = 8
    Output: 4
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

long long hoursNeeded(const vector<int>& piles, int speed) {
    long long hours = 0;
    for (int p : piles) {
        hours += (p + speed - 1) / speed;
    }
    return hours;
}

// Binary search on the answer: a faster speed never needs more hours
int minEatingSpeed(const vector<int>& piles, int h) {
    int low = 1, high = *max_element(piles.begin(), piles.end());
    int ans = high;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (hoursNeeded(piles, mid) <= h) {
            ans = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    return ans;
}

int main() {
    cout << minEatingSpeed({3, 6, 7, 11}, 8) << endl;
    return 0;
}
