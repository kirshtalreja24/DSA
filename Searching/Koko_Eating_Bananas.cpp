/*
    Koko Eating Bananas (LeetCode 875)

    Koko loves to eat bananas. There are n piles of bananas, the i-th pile has
    piles[i] bananas. The guards have gone and will come back in h hours.

    Koko can decide her bananas-per-hour eating speed of k. Each hour, she chooses
    some pile of bananas and eats k bananas from that pile. If the pile has fewer
    than k bananas, she eats all of them instead and will not eat any more bananas
    during that hour.

    Koko likes to eat slowly but still wants to finish eating all the bananas
    before the guards return. Return the minimum integer k such that she can eat
    all the bananas within h hours.

    Constraints:
    1 <= piles.length <= 10^4
    piles.length <= h <= 10^9
    1 <= piles[i] <= 10^9

    Input:  piles = [3, 6, 7, 11], h = 8
    Output: 4

    Input:  piles = [30, 11, 23, 4, 20], h = 5
    Output: 30
    Explanation: one hour per pile, so k must be the largest pile.

    Input:  piles = [30, 11, 23, 4, 20], h = 6
    Output: 23

    Input:  piles = [1000000000], h = 2
    Output: 500000000

    Input:  piles = [312884470], h = 968709470
    Output: 1
    Explanation: h is larger than the pile, so one banana per hour is enough.
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

long long hoursNeeded(const vector<int>& piles, int speed) {
    long long hours = 0;
    for (int p : piles) {
        hours += (p + (long long)speed - 1) / speed;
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
    cout << minEatingSpeed({30, 11, 23, 4, 20}, 5) << endl;
    cout << minEatingSpeed({30, 11, 23, 4, 20}, 6) << endl;
    cout << minEatingSpeed({1000000000}, 2) << endl;
    cout << minEatingSpeed({312884470}, 968709470) << endl;
    return 0;
}
