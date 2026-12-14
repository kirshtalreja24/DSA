/*
    Number of Recent Calls (LeetCode 933)

    ping(t) records a request at time t (in milliseconds, strictly increasing)
    and returns how many requests happened in the range [t - 3000, t].

    Input:  ping(1), ping(100), ping(3001), ping(3002)
    Output: 1 2 3 3
*/

#include <iostream>
#include <queue>
using namespace std;

// Keeps only the requests inside the last 3000 ms; older ones are removed from the front
class RecentCounter {
    queue<int> requests;

public:
    int ping(int t) {
        requests.push(t);
        while (requests.front() < t - 3000) requests.pop();
        return requests.size();
    }
};

int main() {
    RecentCounter counter;
    for (int t : {1, 100, 3001, 3002}) {
        cout << counter.ping(t) << " ";
    }
    cout << endl;
    return 0;
}
