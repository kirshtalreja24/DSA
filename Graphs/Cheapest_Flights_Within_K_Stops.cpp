/*
    Cheapest Flights Within K Stops (LeetCode 787)

    There are n cities connected by some number of flights. You are given an
    array flights where flights[i] = [from_i, to_i, price_i] indicates that
    there is a one-way flight from city from_i to city to_i with cost price_i.

    You are also given three integers src, dst, and k. Return the cheapest price
    from src to dst with at most k stops (so at most k + 1 flights). If there is
    no such route, return -1.

    Constraints:
        1 <= n <= 100
        0 <= flights.length <= (n * (n - 1) / 2)
        flights[i].length == 3
        0 <= from_i, to_i < n
        from_i != to_i
        1 <= price_i <= 10^4
        There will not be any multiple flights between two cities.
        0 <= src, dst, k < n
        src != dst

    Input:  n = 4, flights = [[0,1,100], [1,2,100], [2,0,100], [1,3,600], [2,3,200]],
            src = 0, dst = 3, k = 1
    Output: 700
    Explanation: 0 -> 1 -> 3 costs 700. 0 -> 1 -> 2 -> 3 costs only 400 but
                 uses 2 stops.

    Input:  n = 3, flights = [[0,1,100], [1,2,100], [0,2,500]], src = 0, dst = 2, k = 1
    Output: 200

    Input:  n = 3, flights = [[0,1,100], [1,2,100], [0,2,500]], src = 0, dst = 2, k = 0
    Output: 500
    Explanation: With no stops only the direct flight can be used.

    Input:  n = 2, flights = [[1,0,5]], src = 0, dst = 1, k = 1
    Output: -1
    Explanation: The only flight goes the wrong way, so city 1 is unreachable.

    Input:  n = 4, flights = [[0,1,1], [0,2,5], [1,2,1], [2,3,1]], src = 0, dst = 3, k = 1
    Output: 6
    Explanation: 0 -> 1 -> 2 -> 3 costs 3 but needs 2 stops, so 0 -> 2 -> 3 is used.

    Input:  n = 4, flights = [[0,1,1], [0,2,5], [1,2,1], [2,3,1]], src = 0, dst = 3, k = 2
    Output: 3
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
    cout << findCheapestPrice(2, {{1, 0, 5}}, 0, 1, 1) << endl;
    cout << findCheapestPrice(4, {{0, 1, 1}, {0, 2, 5}, {1, 2, 1}, {2, 3, 1}}, 0, 3, 1) << endl;
    cout << findCheapestPrice(4, {{0, 1, 1}, {0, 2, 5}, {1, 2, 1}, {2, 3, 1}}, 0, 3, 2) << endl;
    return 0;
}
