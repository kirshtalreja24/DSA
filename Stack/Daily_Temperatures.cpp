/*
    Daily Temperatures (LeetCode 739)

    For each day, return how many days you have to wait for a warmer temperature,
    or 0 if there is no warmer day ahead.

    Input:  temperatures = [73, 74, 75, 71, 69, 72, 76, 73]
    Output: [1, 1, 4, 2, 1, 1, 0, 0]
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

int main() {
    for (int x : dailyTemperatures({73, 74, 75, 71, 69, 72, 76, 73})) cout << x << " ";
    cout << endl;
    return 0;
}
