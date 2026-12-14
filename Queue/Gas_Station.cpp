/*
    Gas Station / Circular Tour (LeetCode 134)

    There are n gas stations along a circular route, where the amount of gas at
    the i-th station is gas[i]. You have a car with an unlimited gas tank, and
    it costs cost[i] of gas to travel from the i-th station to the next
    (i + 1)-th station (the last station leads back to station 0). You begin
    the journey with an empty tank at one of the gas stations.

    Given the two integer arrays gas and cost, return the index of the starting
    gas station if you can travel around the circuit once in the clockwise
    direction, otherwise return -1. If a solution exists, it is guaranteed to
    be unique.

    Constraints:
    - n == gas.length == cost.length
    - 1 <= n <= 10^5
    - 0 <= gas[i], cost[i] <= 10^4

    Input:  gas = [1, 2, 3, 4, 5], cost = [3, 4, 5, 1, 2]
    Output: 3
    Explanation: start at 3 with 4 gas; tank after each move is 3, 6, 4, 2, 0.

    Input:  gas = [2, 3, 4], cost = [3, 4, 3]
    Output: -1
    Explanation: total gas 9 is less than total cost 10.

    Input:  gas = [5], cost = [4]
    Output: 0
    Explanation: a single station; 5 gas is enough for the trip of cost 4.

    Input:  gas = [1], cost = [2]
    Output: -1

    Input:  gas = [3, 1, 1], cost = [1, 2, 2]
    Output: 0
    Explanation: tank after each move is 2, 1, 0, so it ends exactly empty.

    Input:  gas = [1, 1, 5], cost = [2, 2, 1]
    Output: 2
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
    cout << canCompleteCircuit({5}, {4}) << endl;
    cout << canCompleteCircuit({1}, {2}) << endl;
    cout << canCompleteCircuit({3, 1, 1}, {1, 2, 2}) << endl;
    cout << canCompleteCircuit({1, 1, 5}, {2, 2, 1}) << endl;
    return 0;
}
