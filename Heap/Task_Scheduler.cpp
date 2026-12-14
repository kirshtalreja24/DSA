/*
    Task Scheduler (LeetCode 621)

    You are given an array of CPU tasks, each labeled with a letter from A to Z,
    and a number n. Each CPU interval can be idle or allow the completion of one
    task. Tasks can be completed in any order, but there is a constraint: there
    has to be a gap of at least n intervals between two tasks with the same label.

    Return the minimum number of CPU intervals required to complete all tasks.

    Constraints:
    - 1 <= tasks.length <= 10^4
    - tasks[i] is an uppercase English letter.
    - 0 <= n <= 100

    Input:  tasks = ["A", "A", "A", "B", "B", "B"], n = 2
    Output: 8
    Explanation: A B idle A B idle A B

    Input:  tasks = ["A", "C", "A", "B", "D", "B"], n = 1
    Output: 6
    Explanation: A B C D A B needs no idle time.

    Input:  tasks = ["A", "A", "A", "B", "B", "B"], n = 3
    Output: 10
    Explanation: A B idle idle A B idle idle A B

    Input:  tasks = ["A", "A", "A", "B", "B", "B"], n = 0
    Output: 6
    Explanation: with no gap required the tasks run back to back.

    Input:  tasks = ["A"], n = 100
    Output: 1

    Input:  tasks = ["A", "A", "A", "A", "A", "A", "B", "C", "D", "E", "F", "G"], n = 2
    Output: 16
    Explanation: A B C A D E A F G A idle idle A idle idle A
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
    cout << leastInterval({'A', 'A', 'A', 'B', 'B', 'B'}, 3) << endl;
    cout << leastInterval({'A', 'A', 'A', 'B', 'B', 'B'}, 0) << endl;
    cout << leastInterval({'A'}, 100) << endl;
    cout << leastInterval({'A', 'A', 'A', 'A', 'A', 'A', 'B', 'C', 'D', 'E', 'F', 'G'}, 2) << endl;
    return 0;
}
