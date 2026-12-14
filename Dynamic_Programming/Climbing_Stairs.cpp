/*
    Climbing Stairs (LeetCode 70) and Min Cost Climbing Stairs (LeetCode 746)

    Climbing Stairs: you can climb 1 or 2 steps at a time. Return the number of
    distinct ways to reach the top of n stairs.
        Input:  n = 2       Output: 2
        Input:  n = 5       Output: 8

    Min Cost Climbing Stairs: cost[i] is paid when you step on stair i. You can
    start at stair 0 or 1 and climb 1 or 2 steps. Return the minimum cost to go
    past the last stair.
        Input:  cost = [10, 15, 20]                           Output: 15
        Input:  cost = [1, 100, 1, 1, 1, 100, 1, 1, 100, 1]   Output: 6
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
    cout << climbStairs(5) << endl;
    cout << minCostClimbingStairs({10, 15, 20}) << endl;
    cout << minCostClimbingStairs({1, 100, 1, 1, 1, 100, 1, 1, 100, 1}) << endl;
    return 0;
}
