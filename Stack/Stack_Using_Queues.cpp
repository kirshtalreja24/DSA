/*
    Implement Stack using Queues (LeetCode 225)

    Implement a last-in-first-out stack with push, pop, top and empty, using
    only standard queue operations.

    Input:  push(1), push(2), top(), pop(), empty()
    Output: 2 2 false
*/

#include <iostream>
#include <queue>
using namespace std;

// After each push, rotate the older elements behind the new one so the front is always the top
class MyStack {
    queue<int> q;

public:
    void push(int x) {
        q.push(x);
        for (int i = 0; i + 1 < (int)q.size(); i++) {
            q.push(q.front());
            q.pop();
        }
    }

    int pop() {
        int top = q.front();
        q.pop();
        return top;
    }

    int top() {
        return q.front();
    }

    bool empty() {
        return q.empty();
    }
};

int main() {
    MyStack st;
    st.push(1);
    st.push(2);
    cout << st.top() << " ";
    cout << st.pop() << " ";
    cout << boolalpha << st.empty() << endl;
    return 0;
}
