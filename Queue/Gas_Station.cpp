/*
    Gas Station / Circular Tour (LeetCode 134)

    There are n gas stations in a circle. gas[i] is the fuel at station i and
    cost[i] is the fuel needed to reach station i + 1. Starting with an empty
    tank, return the index of the station from which you can travel around the
    circle once, or -1 if it is impossible. The answer is unique if it exists.

    Input:  gas = [1, 2, 3, 4, 5], cost = [3, 4, 5, 1, 2]
    Output: 3

    Input:  gas = [2, 3, 4], cost = [3, 4, 3]
    Output: -1
*/

#include <iostream>
#include <vector>
using namespace std;

// If the tank goes negative at station i, no station from start to i can work, so restart at i + 1.
// A full trip is possible only if total gas >= total cost: O(n)
int canCompleteCircuit(const vector<int>& gas, const vector<int>& cost) {
    int total = 0, tank = 0, start = 0;

    for (int i = 0; i < (int)gas.size(); i++) {
        int diff = gas[i] - cost[i];
        total += diff;
        tank += diff;
        if (tank < 0) {
            start = i + 1;
            tank = 0;
        }
    }
    return total >= 0 ? start : -1;
}

int main() {
    cout << canCompleteCircuit({1, 2, 3, 4, 5}, {3, 4, 5, 1, 2}) << endl;
    cout << canCompleteCircuit({2, 3, 4}, {3, 4, 3}) << endl;
    return 0;
}
