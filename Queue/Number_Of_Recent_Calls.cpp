/*
    Number of Recent Calls (LeetCode 933)

    You have a RecentCounter class which counts the number of recent requests
    within a certain time frame. Implement the RecentCounter class:

    - RecentCounter(): initializes the counter with zero recent requests.
    - int ping(int t): adds a new request at time t, where t is a time in
      milliseconds, and returns the number of requests that happened in the
      past 3000 milliseconds, including the new request. That is, it returns
      the number of requests in the inclusive range [t - 3000, t].

    It is guaranteed that every call to ping uses a strictly larger value of t
    than the previous call.

    Constraints:
    - 1 <= t <= 10^9
    - Each test case calls ping with strictly increasing values of t.
    - At most 10^4 calls will be made to ping.

    Input:  ping(1), ping(100), ping(3001), ping(3002)
    Output: 1 2 3 3
    Explanation: for ping(3002) the range is [2, 3002], so the request at 1 no
                 longer counts.

    Input:  ping(5)
    Output: 1

    Input:  ping(1), ping(5000), ping(10000)
    Output: 1 1 1
    Explanation: the requests are more than 3000 ms apart, so only the new one
                 counts each time.

    Input:  ping(1000), ping(4000), ping(4001)
    Output: 1 2 2
    Explanation: 1000 is still inside [1000, 4000] but outside [1001, 4001].

    Input:  ping(1), ping(2), ping(3), ping(4)
    Output: 1 2 3 4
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
    RecentCounter counter1;
    for (int t : {1, 100, 3001, 3002}) {
        cout << counter1.ping(t) << " ";
    }
    cout << endl;

    RecentCounter counter2;
    for (int t : {5}) {
        cout << counter2.ping(t) << " ";
    }
    cout << endl;

    RecentCounter counter3;
    for (int t : {1, 5000, 10000}) {
        cout << counter3.ping(t) << " ";
    }
    cout << endl;

    RecentCounter counter4;
    for (int t : {1000, 4000, 4001}) {
        cout << counter4.ping(t) << " ";
    }
    cout << endl;

    RecentCounter counter5;
    for (int t : {1, 2, 3, 4}) {
        cout << counter5.ping(t) << " ";
    }
    cout << endl;
    return 0;
}
