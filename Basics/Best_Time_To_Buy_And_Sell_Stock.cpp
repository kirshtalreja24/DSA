/*
    Best Time to Buy and Sell Stock (LeetCode 121)

    prices[i] is the price of a stock on day i. Choose one day to buy and a later
    day to sell. Return the maximum profit, or 0 if no profit is possible.

    Input:  prices = [7, 1, 5, 3, 6, 4]
    Output: 5
    (buy on day 1 at price 1, sell on day 4 at price 6)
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
    vector<int> prices = {7, 1, 5, 3, 6, 4};
    cout << maxProfit(prices) << endl;
    return 0;
}
