/*
    Best Time to Buy and Sell Stock with Cooldown (LeetCode 309)

    You are given an array prices where prices[i] is the price of a given stock
    on the i-th day. Find the maximum profit you can achieve. You may complete
    as many transactions as you like (buy one and sell one share of the stock
    multiple times) with the following restrictions:

        - After you sell your stock, you cannot buy stock on the next day
          (a cooldown of one day).
        - You may not engage in multiple transactions simultaneously, so you
          must sell the stock before you buy again.

    If no profit is possible, return 0.

    Constraints:
        1 <= prices.length <= 5000
        0 <= prices[i] <= 1000

    Input:  prices = [1, 2, 3, 0, 2]
    Output: 3
    Explanation: transactions = [buy, sell, cooldown, buy, sell]
                 profit = (2 - 1) + (2 - 0) = 3

    Input:  prices = [1]
    Output: 0
    Explanation: a single day leaves no time to sell.

    Input:  prices = [5, 4, 3, 2, 1]
    Output: 0
    Explanation: prices only fall, so the best choice is to never buy.

    Input:  prices = [1, 2, 4]
    Output: 3
    Explanation: buy at 1 and sell at 4.

    Input:  prices = [6, 1, 3, 2, 4, 7]
    Output: 6
    Explanation: buy at 1 and sell at 7. Selling at 3 forces a cooldown on the
                 day the price is 2, so two trades only earn (3 - 1) + (7 - 4) = 5.
*/

#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

// State machine DP for each day:
//   hold = best profit while holding a share
//   sold = best profit on the day just sold (tomorrow is a cooldown)
//   rest = best profit while not holding and free to buy
int maxProfit(const vector<int>& prices) {
    int hold = INT_MIN, sold = 0, rest = 0;
    for (int price : prices) {
        int prevSold = sold;
        sold = hold + price;
        hold = max(hold, rest - price);
        rest = max(rest, prevSold);
    }
    return max(sold, rest);
}

int main() {
    cout << maxProfit({1, 2, 3, 0, 2}) << endl;
    cout << maxProfit({1}) << endl;
    cout << maxProfit({5, 4, 3, 2, 1}) << endl;
    cout << maxProfit({1, 2, 4}) << endl;
    cout << maxProfit({6, 1, 3, 2, 4, 7}) << endl;
    return 0;
}
