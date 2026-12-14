/*
    Coin Change (LeetCode 322) and Coin Change II (LeetCode 518)

    Each coin can be used any number of times.
    I:  return the fewest coins that make up amount, or -1 if impossible.
    II: return the number of combinations that make up amount.

    Input:  coins = [1, 2, 5], amount = 11
    Output: 3
    (5 + 5 + 1)

    Input:  coins = [2], amount = 3
    Output: -1

    II:
    Input:  coins = [1, 2, 5], amount = 5
    Output: 4
    (5, 2+2+1, 2+1+1+1, 1+1+1+1+1)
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
    cout << change(5, {1, 2, 5}) << endl;
    return 0;
}
