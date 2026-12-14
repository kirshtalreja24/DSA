/*
    Unbounded Knapsack (GeeksforGeeks, Knapsack with Duplicate Items) and Rod Cutting (GeeksforGeeks)

    Unbounded Knapsack: you are given a set of items, each with a weight wt[i]
    and a value val[i], and a knapsack with a weight limit W. Fill the knapsack
    so that the total weight is at most W and the total value is as large as
    possible, and return that maximum value. Unlike 0/1 knapsack, each item can
    be taken any number of times.

    Constraints:
        1 <= val.size() = wt.size() <= 1000
        1 <= W <= 1000
        1 <= val[i], wt[i] <= 100

        Input:  values = [10, 40, 50, 70], weights = [1, 3, 4, 5], W = 8
        Output: 110
        Explanation: two items of weight 4, or weights 3 + 5.

        Input:  values = [1, 1], weights = [2, 1], W = 3
        Output: 3
        Explanation: take the weight 1 item three times.

        Input:  values = [6, 1, 7, 7], weights = [1, 3, 4, 5], W = 8
        Output: 48
        Explanation: take the weight 1 item (value 6) eight times.

        Input:  values = [6, 8, 7, 100], weights = [2, 3, 4, 5], W = 1
        Output: 0
        Explanation: every item is heavier than the knapsack.

    Rod Cutting: you are given a rod of length n and an array price[] where
    price[i] is the price of a piece of length i + 1. Cut the rod into pieces
    (or leave it whole) so that the total price of the pieces is as large as
    possible, and return that maximum value. Here n is the size of price[].

    Constraints:
        1 <= price.size() <= 10^3
        1 <= price[i] <= 10^6

        Input:  price = [1, 5, 8, 9, 10, 17, 17, 20], n = 8
        Output: 22
        Explanation: pieces of length 2 and 6 (5 + 17).

        Input:  price = [3, 5, 8, 9, 10, 17, 17, 20], n = 8
        Output: 24
        Explanation: eight pieces of length 1 (8 * 3).

        Input:  price = [3], n = 1
        Output: 3
        Explanation: a rod of length 1 cannot be cut.

        Input:  price = [1, 10, 3, 1, 3, 1, 5, 9], n = 8
        Output: 40
        Explanation: four pieces of length 2 (4 * 10).
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Capacities go from low to high, so an item can be added again in the same pass: O(n * W)
int unboundedKnapsack(const vector<int>& val, const vector<int>& wt, int W) {
    vector<int> dp(W + 1, 0);
    for (int i = 0; i < (int)val.size(); i++) {
        for (int w = wt[i]; w <= W; w++) {
            dp[w] = max(dp[w], val[i] + dp[w - wt[i]]);
        }
    }
    return dp[W];
}

// Rod cutting is unbounded knapsack where piece length i + 1 has value price[i]
int rodCutting(const vector<int>& price, int n) {
    vector<int> lengths(price.size());
    for (int i = 0; i < (int)price.size(); i++) lengths[i] = i + 1;
    return unboundedKnapsack(price, lengths, n);
}

int main() {
    cout << unboundedKnapsack({10, 40, 50, 70}, {1, 3, 4, 5}, 8) << endl;
    cout << unboundedKnapsack({1, 1}, {2, 1}, 3) << endl;
    cout << unboundedKnapsack({6, 1, 7, 7}, {1, 3, 4, 5}, 8) << endl;
    cout << unboundedKnapsack({6, 8, 7, 100}, {2, 3, 4, 5}, 1) << endl;
    cout << rodCutting({1, 5, 8, 9, 10, 17, 17, 20}, 8) << endl;
    cout << rodCutting({3, 5, 8, 9, 10, 17, 17, 20}, 8) << endl;
    cout << rodCutting({3}, 1) << endl;
    cout << rodCutting({1, 10, 3, 1, 3, 1, 5, 9}, 8) << endl;
    return 0;
}
