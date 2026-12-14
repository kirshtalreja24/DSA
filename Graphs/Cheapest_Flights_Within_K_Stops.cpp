/*
    Cheapest Flights Within K Stops (LeetCode 787)

    flights[i] = (from, to, price). Return the cheapest price from src to dst
    using at most k stops (k + 1 flights), or -1 if there is no such route.

    Input:  n = 4, flights = [[0,1,100], [1,2,100], [2,0,100], [1,3,600], [2,3,200]],
            src = 0, dst = 3, k = 1
    Output: 700

    Input:  n = 3, flights = [[0,1,100], [1,2,100], [0,2,500]], src = 0, dst = 2, k = 1
    Output: 200

    Input:  same flights, k = 0
    Output: 500
*/

#include <iostream>
#include <vector>
#include <climits>
using namespace std;

// Bellman-Ford limited to k + 1 rounds; each round reads the previous round's prices,
// so one round can never chain two flights together: O(k * E)
int findCheapestPrice(int n, const vector<vector<int>>& flights, int src, int dst, int k) {
    vector<int> price(n, INT_MAX);
    price[src] = 0;

    for (int round = 0; round <= k; round++) {
        vector<int> next = price;
        for (auto& f : flights) {
            if (price[f[0]] != INT_MAX && price[f[0]] + f[2] < next[f[1]]) {
                next[f[1]] = price[f[0]] + f[2];
            }
        }
        price = next;
    }
    return price[dst] == INT_MAX ? -1 : price[dst];
}

int main() {
    cout << findCheapestPrice(4, {{0, 1, 100}, {1, 2, 100}, {2, 0, 100}, {1, 3, 600}, {2, 3, 200}}, 0, 3, 1) << endl;
    cout << findCheapestPrice(3, {{0, 1, 100}, {1, 2, 100}, {0, 2, 500}}, 0, 2, 1) << endl;
    cout << findCheapestPrice(3, {{0, 1, 100}, {1, 2, 100}, {0, 2, 500}}, 0, 2, 0) << endl;
    return 0;
}
