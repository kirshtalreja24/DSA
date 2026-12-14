/*
    Coin Change (LeetCode 322) and Coin Change II (LeetCode 518)

    You are given an integer array coins representing coins of different
    denominations and an integer amount representing a total amount of money.
    You have an infinite number of each kind of coin.

    I:  Return the fewest number of coins that you need to make up that amount.
        If that amount of money cannot be made up by any combination of the
        coins, return -1.

    Constraints:
        1 <= coins.length <= 12
        1 <= coins[i] <= 2^31 - 1
        0 <= amount <= 10^4

    Input:  coins = [1, 2, 5], amount = 11
    Output: 3
    Explanation: 11 = 5 + 5 + 1

    Input:  coins = [2], amount = 3
    Output: -1

    Input:  coins = [1], amount = 0
    Output: 0
    Explanation: no coins are needed to make 0.

    Input:  coins = [3, 7], amount = 5
    Output: -1

    Input:  coins = [186, 419, 83, 408], amount = 6249
    Output: 20

    II: Return the number of combinations that make up that amount. If that
        amount of money cannot be made up by any combination of the coins,
        return 0. Combinations that differ only in the order of the coins are
        counted once. The answer is guaranteed to fit into a signed 32-bit
        integer.

    Constraints:
        1 <= coins.length <= 300
        1 <= coins[i] <= 5000
        All the values of coins are unique.
        0 <= amount <= 5000

    Input:  coins = [1, 2, 5], amount = 5
    Output: 4
    Explanation: 5, 2+2+1, 2+1+1+1, 1+1+1+1+1

    Input:  coins = [2], amount = 3
    Output: 0

    Input:  coins = [10], amount = 10
    Output: 1

    Input:  coins = [7], amount = 0
    Output: 1
    Explanation: the empty combination makes 0.

    Input:  coins = [1, 2, 3], amount = 4
    Output: 4
    Explanation: 1+1+1+1, 1+1+2, 2+2, 1+3
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// dp[a] = fewest coins for amount a = 1 + min(dp[a - coin]): O(amount * coins)
int coinChange(const vector<int>& coins, int amount) {
    const int INF = amount + 1;
    vector<int> dp(amount + 1, INF);
    dp[0] = 0;

    for (int a = 1; a <= amount; a++) {
        for (int coin : coins) {
            if (coin <= a) dp[a] = min(dp[a], dp[a - coin] + 1);
        }
    }
    return dp[amount] == INF ? -1 : dp[amount];
}

// Coins in the outer loop count each combination once (order does not matter)
int change(int amount, const vector<int>& coins) {
    vector<long long> dp(amount + 1, 0);
    dp[0] = 1;

    for (int coin : coins) {
        for (int a = coin; a <= amount; a++) {
            dp[a] += dp[a - coin];
        }
    }
    return dp[amount];
}

int main() {
    cout << coinChange({1, 2, 5}, 11) << endl;
    cout << coinChange({2}, 3) << endl;
    cout << coinChange({1}, 0) << endl;
    cout << coinChange({3, 7}, 5) << endl;
    cout << coinChange({186, 419, 83, 408}, 6249) << endl;
    cout << change(5, {1, 2, 5}) << endl;
    cout << change(3, {2}) << endl;
    cout << change(10, {10}) << endl;
    cout << change(0, {7}) << endl;
    cout << change(4, {1, 2, 3}) << endl;
    return 0;
}
