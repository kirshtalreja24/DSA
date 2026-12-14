/*
    Climbing Stairs (LeetCode 70) and Min Cost Climbing Stairs (LeetCode 746)

    Climbing Stairs: you are climbing a staircase. It takes n steps to reach the
    top. Each time you can either climb 1 or 2 steps. In how many distinct ways
    can you climb to the top?

    Constraints:
        1 <= n <= 45

        Input:  n = 2       Output: 2
        Explanation: 1 + 1, or 2.

        Input:  n = 3       Output: 3
        Explanation: 1 + 1 + 1, 1 + 2, or 2 + 1.

        Input:  n = 1       Output: 1

        Input:  n = 5       Output: 8

        Input:  n = 45      Output: 1836311903
        Explanation: the largest allowed n; the answer still fits in an int.

    Min Cost Climbing Stairs: you are given an integer array cost where cost[i]
    is the cost of the i-th step on a staircase. Once you pay the cost, you can
    climb either one or two steps. You can start from the step with index 0 or
    the step with index 1. Return the minimum cost to reach the top of the floor
    (the position just past the last step).

    Constraints:
        2 <= cost.length <= 1000
        0 <= cost[i] <= 999

        Input:  cost = [10, 15, 20]                           Output: 15
        Explanation: start at index 1, pay 15 and climb two steps to the top.

        Input:  cost = [1, 100, 1, 1, 1, 100, 1, 1, 100, 1]   Output: 6
        Explanation: start at index 0 and step on indices 0, 2, 4, 6, 7, 9.

        Input:  cost = [0, 0]                                 Output: 0

        Input:  cost = [5, 10]                                Output: 5
        Explanation: start at index 0, pay 5 and climb two steps to the top.

        Input:  cost = [3, 2, 5]                              Output: 2
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// ways(i) = ways(i - 1) + ways(i - 2), kept in two variables: O(n) time, O(1) space
int climbStairs(int n) {
    int prev2 = 1, prev1 = 1;
    for (int i = 2; i <= n; i++) {
        int curr = prev1 + prev2;
        prev2 = prev1;
        prev1 = curr;
    }
    return prev1;
}

// dp[i] = cheapest cost to stand on stair i = cost[i] + min(dp[i - 1], dp[i - 2])
int minCostClimbingStairs(const vector<int>& cost) {
    int n = cost.size();
    vector<int> dp(n);
    dp[0] = cost[0];
    dp[1] = cost[1];
    for (int i = 2; i < n; i++) {
        dp[i] = cost[i] + min(dp[i - 1], dp[i - 2]);
    }
    return min(dp[n - 1], dp[n - 2]);
}

int main() {
    cout << climbStairs(2) << endl;
    cout << climbStairs(3) << endl;
    cout << climbStairs(1) << endl;
    cout << climbStairs(5) << endl;
    cout << climbStairs(45) << endl;
    cout << minCostClimbingStairs({10, 15, 20}) << endl;
    cout << minCostClimbingStairs({1, 100, 1, 1, 1, 100, 1, 1, 100, 1}) << endl;
    cout << minCostClimbingStairs({0, 0}) << endl;
    cout << minCostClimbingStairs({5, 10}) << endl;
    cout << minCostClimbingStairs({3, 2, 5}) << endl;
    return 0;
}
