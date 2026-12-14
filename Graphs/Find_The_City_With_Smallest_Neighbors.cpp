/*
    Find the City With the Smallest Number of Neighbors at a Threshold Distance (LeetCode 1334)

    edges[i] = (from, to, weight) is an undirected road. Return the city that can
    reach the fewest other cities within distanceThreshold. If there is a tie,
    return the city with the largest number.

    Input:  n = 4, edges = [[0,1,3], [1,2,1], [1,3,4], [2,3,1]], distanceThreshold = 4
    Output: 3

    Input:  n = 5, edges = [[0,1,2], [0,4,8], [1,2,3], [1,4,2], [2,3,1], [3,4,1]],
            distanceThreshold = 2
    Output: 0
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
    return 0;
}
