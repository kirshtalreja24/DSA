/*
    Last Stone Weight (LeetCode 1046)

    Each turn, smash the two heaviest stones x <= y together: if x == y both are
    destroyed, otherwise a stone of weight y - x remains. Return the weight of the
    last stone left, or 0 if none are left.

    Input:  stones = [2, 7, 4, 1, 8, 1]
    Output: 1
*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

// A max-heap always gives the two heaviest stones: O(n log n)
int lastStoneWeight(const vector<int>& stones) {
    priority_queue<int> maxHeap(stones.begin(), stones.end());

    while (maxHeap.size() > 1) {
        int y = maxHeap.top();
        maxHeap.pop();
        int x = maxHeap.top();
        maxHeap.pop();
        if (y != x) maxHeap.push(y - x);
    }
    return maxHeap.empty() ? 0 : maxHeap.top();
}

int main() {
    cout << lastStoneWeight({2, 7, 4, 1, 8, 1}) << endl;
    return 0;
}
