/*
    Unbounded Knapsack and Rod Cutting

    Unbounded Knapsack: like 0/1 knapsack, but every item can be taken any number
    of times.
        Input:  values = [10, 40, 50, 70], weights = [1, 3, 4, 5], W = 8
        Output: 110
        (two items of weight 4, or weights 3 + 5)

    Rod Cutting: price[i] is the price of a piece of length i + 1. Cut a rod of
    length n into pieces to get the maximum total price.
        Input:  price = [1, 5, 8, 9, 10, 17, 17, 20], n = 8
        Output: 22
        (pieces of length 2 and 6)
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
    cout << rodCutting({1, 5, 8, 9, 10, 17, 17, 20}, 8) << endl;
    return 0;
}
