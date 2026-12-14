/*
    Daily Temperatures (LeetCode 739)

    Given an array of integers temperatures representing the daily temperatures,
    return an array answer such that answer[i] is the number of days you have to
    wait after the i-th day to get a warmer temperature. If there is no future
    day for which this is possible, keep answer[i] == 0 instead.

    A warmer day means a strictly higher temperature; an equal temperature does
    not count.

    Constraints:
    - 1 <= temperatures.length <= 10^5
    - 30 <= temperatures[i] <= 100

    Input:  temperatures = [73, 74, 75, 71, 69, 72, 76, 73]
    Output: [1, 1, 4, 2, 1, 1, 0, 0]

    Input:  temperatures = [30, 40, 50, 60]
    Output: [1, 1, 1, 0]
    Explanation: Strictly increasing, so every day waits one day except the last.

    Input:  temperatures = [90, 80, 70, 60]
    Output: [0, 0, 0, 0]
    Explanation: Strictly decreasing, so no day ever sees a warmer one.

    Input:  temperatures = [50]
    Output: [0]

    Input:  temperatures = [70, 70, 71]
    Output: [2, 1, 0]
    Explanation: Equal temperatures are not warmer, so day 0 waits for 71.
*/

#include <iostream>
#include <vector>
#include <stack>
using namespace std;

// Stack of days still waiting for a warmer day; a warmer day resolves all colder ones on top: O(n)
vector<int> dailyTemperatures(const vector<int>& temps) {
    vector<int> answer(temps.size(), 0);
    stack<int> st;

    for (int i = 0; i < (int)temps.size(); i++) {
        while (!st.empty() && temps[i] > temps[st.top()]) {
            answer[st.top()] = i - st.top();
            st.pop();
        }
        st.push(i);
    }
    return answer;
}

void print(const vector<int>& v) {
    cout << "[";
    for (int i = 0; i < (int)v.size(); i++) {
        if (i > 0) cout << ", ";
        cout << v[i];
    }
    cout << "]" << endl;
}

int main() {
    print(dailyTemperatures({73, 74, 75, 71, 69, 72, 76, 73}));
    print(dailyTemperatures({30, 40, 50, 60}));
    print(dailyTemperatures({90, 80, 70, 60}));
    print(dailyTemperatures({50}));
    print(dailyTemperatures({70, 70, 71}));
    return 0;
}
