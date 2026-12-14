/*
    Task Scheduler (LeetCode 621)

    Each task takes one unit of time. The same task must be separated by at least
    n units, during which the CPU can run other tasks or stay idle. Return the
    least number of units needed to finish all tasks.

    Input:  tasks = ["A", "A", "A", "B", "B", "B"], n = 2
    Output: 8
    (A B idle A B idle A B)

    Input:  tasks = ["A", "C", "A", "B", "D", "B"], n = 1
    Output: 6
*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

// Each round of n + 1 slots runs the most frequent remaining tasks first (max-heap).
// Only the last round may end early; every other round counts as full
int leastInterval(const vector<char>& tasks, int n) {
    int count[26] = {0};
    for (char t : tasks) count[t - 'A']++;

    priority_queue<int> maxHeap;
    for (int c : count) {
        if (c > 0) maxHeap.push(c);
    }

    int time = 0;
    while (!maxHeap.empty()) {
        vector<int> leftover;
        int slots = 0;
        for (int i = 0; i <= n && !maxHeap.empty(); i++) {
            int c = maxHeap.top();
            maxHeap.pop();
            if (c > 1) leftover.push_back(c - 1);
            slots++;
        }
        for (int c : leftover) maxHeap.push(c);

        time += maxHeap.empty() ? slots : n + 1;
    }
    return time;
}

int main() {
    cout << leastInterval({'A', 'A', 'A', 'B', 'B', 'B'}, 2) << endl;
    cout << leastInterval({'A', 'C', 'A', 'B', 'D', 'B'}, 1) << endl;
    return 0;
}
