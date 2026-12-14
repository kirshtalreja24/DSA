/*
    Best Time to Buy and Sell Stock with Cooldown (LeetCode 309)

    You may complete as many transactions as you like, but you cannot hold more
    than one share, and after selling you must wait one day before buying again.
    Return the maximum profit.

    Input:  prices = [1, 2, 3, 0, 2]
    Output: 3
    (buy, sell, cooldown, buy, sell)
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
    return 0;
}
