/*
    Best Time to Buy and Sell Stock (LeetCode 121)

    You are given an array prices where prices[i] is the price of a given stock
    on the i-th day.

    You want to maximize your profit by choosing a single day to buy one stock
    and choosing a different day in the future to sell that stock. You may
    complete at most one transaction, and you must buy before you sell.

    Return the maximum profit you can achieve from this transaction. If you
    cannot achieve any profit, return 0.

    Constraints:
        1 <= prices.length <= 10^5
        0 <= prices[i] <= 10^4

    Input:  prices = [7, 1, 5, 3, 6, 4]
    Output: 5
    Explanation: buy on day 1 at price 1, sell on day 4 at price 6.
    Selling on day 0 at price 7 is not allowed, because you must buy before you sell.

    Input:  prices = [7, 6, 4, 3, 1]
    Output: 0
    Explanation: prices only fall, so no transaction gives a profit.

    Input:  prices = [5]
    Output: 0
    Explanation: with a single day there is no later day to sell on.

    Input:  prices = [3, 3, 3, 3]
    Output: 0

    Input:  prices = [2, 4, 1, 7]
    Output: 6
    Explanation: buy at 1 on day 2 and sell at 7 on day 3.

    Input:  prices = [0, 10000]
    Output: 10000
*/

#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

// Tracks the lowest price so far and the best profit from selling today: O(n)
int maxProfit(const vector<int>& prices) {
    int minPrice = INT_MAX;
    int best = 0;

    for (int price : prices) {
        minPrice = min(minPrice, price);
        best = max(best, price - minPrice);
    }
    return best;
}

int main() {
    vector<vector<int>> tests = {
        {7, 1, 5, 3, 6, 4},
        {7, 6, 4, 3, 1},
        {5},
        {3, 3, 3, 3},
        {2, 4, 1, 7},
        {0, 10000}
    };

    for (auto& prices : tests) {
        cout << maxProfit(prices) << endl;
    }
    return 0;
}
