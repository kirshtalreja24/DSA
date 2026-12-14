/*
    Find the City With the Smallest Number of Neighbors at a Threshold Distance (LeetCode 1334)

    There are n cities numbered from 0 to n - 1. Given the array edges where
    edges[i] = [from_i, to_i, weight_i] represents a bidirectional and weighted
    edge between cities from_i and to_i, and given the integer
    distanceThreshold.

    Return the city with the smallest number of cities that are reachable
    through some path and whose distance is at most distanceThreshold. If there
    are multiple such cities, return the city with the greatest number.

    Notice that the distance of a path connecting cities i and j is equal to
    the sum of the edges' weights along that path.

    Constraints:
        2 <= n <= 100
        1 <= edges.length <= n * (n - 1) / 2
        edges[i].length == 3
        0 <= from_i < to_i < n
        1 <= weight_i, distanceThreshold <= 10^4
        All pairs (from_i, to_i) are distinct.

    Input:  n = 4, edges = [[0,1,3], [1,2,1], [1,3,4], [2,3,1]], distanceThreshold = 4
    Output: 3
    Explanation: Cities reachable within distance 4:
                 0 -> [1, 2], 1 -> [0, 2, 3], 2 -> [0, 1, 3], 3 -> [1, 2].
                 Cities 0 and 3 both reach 2 cities; 3 is the greater number.

    Input:  n = 5, edges = [[0,1,2], [0,4,8], [1,2,3], [1,4,2], [2,3,1], [3,4,1]],
            distanceThreshold = 2
    Output: 0
    Explanation: City 0 reaches only city 1; every other city reaches at least 2.

    Input:  n = 2, edges = [[0,1,5]], distanceThreshold = 4
    Output: 1
    Explanation: The road is too long, so both cities reach 0 cities; 1 is greater.

    Input:  n = 3, edges = [[0,1,1]], distanceThreshold = 1
    Output: 2
    Explanation: City 2 is not connected to anything, so it reaches 0 cities.

    Input:  n = 3, edges = [[0,1,1], [1,2,1]], distanceThreshold = 5
    Output: 2
    Explanation: Every city reaches both others, so the greatest number wins.
*/

#include <iostream>
#include <vector>
using namespace std;

const int INF = 1e9;

// Floyd-Warshall gives every pairwise distance, then count the reachable cities of each city: O(n^3)
int findTheCity(int n, const vector<vector<int>>& edges, int distanceThreshold) {
    vector<vector<int>> dist(n, vector<int>(n, INF));
    for (int i = 0; i < n; i++) dist[i][i] = 0;
    for (auto& e : edges) {
        dist[e[0]][e[1]] = e[2];
        dist[e[1]][e[0]] = e[2];
    }

    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (dist[i][k] + dist[k][j] < dist[i][j]) dist[i][j] = dist[i][k] + dist[k][j];
            }
        }
    }

    int bestCity = -1, bestCount = n + 1;
    for (int i = 0; i < n; i++) {
        int count = 0;
        for (int j = 0; j < n; j++) {
            if (i != j && dist[i][j] <= distanceThreshold) count++;
        }
        if (count <= bestCount) {
            bestCount = count;
            bestCity = i;
        }
    }
    return bestCity;
}

int main() {
    cout << findTheCity(4, {{0, 1, 3}, {1, 2, 1}, {1, 3, 4}, {2, 3, 1}}, 4) << endl;
    cout << findTheCity(5, {{0, 1, 2}, {0, 4, 8}, {1, 2, 3}, {1, 4, 2}, {2, 3, 1}, {3, 4, 1}}, 2) << endl;
    cout << findTheCity(2, {{0, 1, 5}}, 4) << endl;
    cout << findTheCity(3, {{0, 1, 1}}, 1) << endl;
    cout << findTheCity(3, {{0, 1, 1}, {1, 2, 1}}, 5) << endl;
    return 0;
}
