/*
    Course Schedule (LeetCode 207) and Course Schedule II (LeetCode 210)

    prerequisites[i] = [a, b] means course b must be taken before course a.
    I:  return true if all courses can be finished.
    II: return an order to take all courses, or [] if impossible.

    Input:  numCourses = 2, prerequisites = [[1, 0]]
    Output: true

    Input:  numCourses = 2, prerequisites = [[1, 0], [0, 1]]
    Output: false

    Input:  numCourses = 4, prerequisites = [[1, 0], [2, 0], [3, 1], [3, 2]]
    Output: [0, 1, 2, 3]
*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

// Kahn's algorithm (topological sort): take courses whose prerequisites are all done.
// If some courses are never freed, there is a cycle: O(V + E)
vector<int> findOrder(int numCourses, const vector<vector<int>>& prerequisites) {
    vector<vector<int>> adj(numCourses);
    vector<int> indegree(numCourses, 0);
    for (auto& p : prerequisites) {
        adj[p[1]].push_back(p[0]);
        indegree[p[0]]++;
    }

    queue<int> q;
    for (int i = 0; i < numCourses; i++) {
        if (indegree[i] == 0) q.push(i);
    }

    vector<int> order;
    while (!q.empty()) {
        int course = q.front();
        q.pop();
        order.push_back(course);
        for (int next : adj[course]) {
            if (--indegree[next] == 0) q.push(next);
        }
    }

    if ((int)order.size() != numCourses) return {};
    return order;
}

bool canFinish(int numCourses, const vector<vector<int>>& prerequisites) {
    return (int)findOrder(numCourses, prerequisites).size() == numCourses;
}

int main() {
    cout << boolalpha;
    cout << canFinish(2, {{1, 0}}) << endl;
    cout << canFinish(2, {{1, 0}, {0, 1}}) << endl;

    for (int c : findOrder(4, {{1, 0}, {2, 0}, {3, 1}, {3, 2}})) cout << c << " ";
    cout << endl;
    return 0;
}
