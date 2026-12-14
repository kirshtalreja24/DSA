/*
    Course Schedule (LeetCode 207) and Course Schedule II (LeetCode 210)

    There are a total of numCourses courses you have to take, labeled from 0 to
    numCourses - 1. You are given an array prerequisites where
    prerequisites[i] = [a_i, b_i] indicates that you must take course b_i first
    if you want to take course a_i. For example, the pair [0, 1] means that to
    take course 0 you have to first take course 1.

    Course Schedule I:  return true if you can finish all courses, otherwise
                        return false.
    Course Schedule II: return an ordering of courses you should take to finish
                        all courses. If there are many valid answers, return any
                        of them. If it is impossible to finish all courses,
                        return an empty array.
    (The program prints the order Kahn's algorithm finds, taking ready courses
    in increasing label order at the start.)

    Constraints (I):
        1 <= numCourses <= 2000
        0 <= prerequisites.length <= 5000
        prerequisites[i].length == 2
        0 <= a_i, b_i < numCourses
        All the pairs prerequisites[i] are unique.

    Constraints (II):
        1 <= numCourses <= 2000
        0 <= prerequisites.length <= numCourses * (numCourses - 1)
        prerequisites[i].length == 2
        0 <= a_i, b_i < numCourses
        a_i != b_i
        All the pairs [a_i, b_i] are distinct.

    Course Schedule I

    Input:  numCourses = 2, prerequisites = [[1, 0]]
    Output: true
    Explanation: Take course 0, then course 1.

    Input:  numCourses = 2, prerequisites = [[1, 0], [0, 1]]
    Output: false
    Explanation: Each course needs the other one first, which is a cycle.

    Input:  numCourses = 3, prerequisites = [[1, 0], [2, 1], [0, 2]]
    Output: false
    Explanation: 0 -> 1 -> 2 -> 0 is a cycle.

    Course Schedule II

    Input:  numCourses = 4, prerequisites = [[1, 0], [2, 0], [3, 1], [3, 2]]
    Output: [0, 1, 2, 3]
    Explanation: [0, 2, 1, 3] is also correct.

    Input:  numCourses = 1, prerequisites = []
    Output: [0]

    Input:  numCourses = 3, prerequisites = [[0, 1], [1, 2], [2, 0]]
    Output: []
    Explanation: The courses form a cycle, so there is no valid order.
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

void printOrder(const vector<int>& order) {
    cout << "[";
    for (int i = 0; i < (int)order.size(); i++) cout << (i > 0 ? ", " : "") << order[i];
    cout << "]" << endl;
}

int main() {
    cout << boolalpha;
    cout << canFinish(2, {{1, 0}}) << endl;
    cout << canFinish(2, {{1, 0}, {0, 1}}) << endl;
    cout << canFinish(3, {{1, 0}, {2, 1}, {0, 2}}) << endl;

    printOrder(findOrder(4, {{1, 0}, {2, 0}, {3, 1}, {3, 2}}));
    printOrder(findOrder(1, {}));
    printOrder(findOrder(3, {{0, 1}, {1, 2}, {2, 0}}));
    return 0;
}
