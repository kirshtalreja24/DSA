/*
    Last Stone Weight (LeetCode 1046)

    You are given an array of integers stones where stones[i] is the weight of the
    ith stone.

    We are playing a game with the stones. On each turn, we choose the heaviest
    two stones and smash them together. Suppose the heaviest two stones have
    weights x and y with x <= y. The result of this smash is:
    - If x == y, both stones are destroyed.
    - If x != y, the stone of weight x is destroyed, and the stone of weight y has
      new weight y - x.

    At the end of the game, there is at most one stone left. Return the weight of
    the last remaining stone. If there are no stones left, return 0.

    Constraints:
    - 1 <= stones.length <= 30
    - 1 <= stones[i] <= 1000

    Input:  stones = [2, 7, 4, 1, 8, 1]
    Output: 1
    Explanation: 7 and 8 give 1 -> [2, 4, 1, 1, 1]; 2 and 4 give 2 -> [2, 1, 1, 1];
                 2 and 1 give 1 -> [1, 1, 1]; 1 and 1 are destroyed -> [1].

    Input:  stones = [1]
    Output: 1
    Explanation: a single stone is never smashed.

    Input:  stones = [3, 3]
    Output: 0

    Input:  stones = [10, 4, 2, 10]
    Output: 2
    Explanation: the two 10s destroy each other, then 4 and 2 leave a stone of weight 2.

    Input:  stones = [1000, 1, 1, 1]
    Output: 997

    Input:  stones = [5, 5, 5, 5]
    Output: 0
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
    cout << lastStoneWeight({1}) << endl;
    cout << lastStoneWeight({3, 3}) << endl;
    cout << lastStoneWeight({10, 4, 2, 10}) << endl;
    cout << lastStoneWeight({1000, 1, 1, 1}) << endl;
    cout << lastStoneWeight({5, 5, 5, 5}) << endl;
    return 0;
}
