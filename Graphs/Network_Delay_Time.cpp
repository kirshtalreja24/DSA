/*
    Network Delay Time (LeetCode 743)

    times[i] = (u, v, w) means a signal takes w time to go from node u to node v.
    A signal is sent from node k. Return the time until all n nodes receive it,
    or -1 if some node never does. Nodes are numbered 1 to n.

    Input:  times = [[2, 1, 1], [2, 3, 1], [3, 4, 1]], n = 4, k = 2
    Output: 2

    Input:  times = [[1, 2, 1]], n = 2, k = 2
    Output: -1
*/

#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <algorithm>
#include <functional>
using namespace std;

// Dijkstra from k; the answer is the largest of the shortest distances: O(E log V)
int networkDelayTime(const vector<vector<int>>& times, int n, int k) {
    vector<vector<pair<int, int>>> adj(n + 1);
    for (auto& t : times) adj[t[0]].push_back({t[1], t[2]});

    vector<int> dist(n + 1, INT_MAX);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    dist[k] = 0;
    pq.push({0, k});

    while (!pq.empty()) {
        int d = pq.top().first, node = pq.top().second;
        pq.pop();
        if (d > dist[node]) continue;

        for (auto& edge : adj[node]) {
            if (d + edge.second < dist[edge.first]) {
                dist[edge.first] = d + edge.second;
                pq.push({dist[edge.first], edge.first});
            }
        }
    }

    int answer = *max_element(dist.begin() + 1, dist.end());
    return answer == INT_MAX ? -1 : answer;
}

int main() {
    cout << networkDelayTime({{2, 1, 1}, {2, 3, 1}, {3, 4, 1}}, 4, 2) << endl;
    cout << networkDelayTime({{1, 2, 1}}, 2, 2) << endl;
    return 0;
}
