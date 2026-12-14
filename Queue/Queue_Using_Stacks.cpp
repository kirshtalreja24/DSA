/*
    Implement Queue using Stacks (LeetCode 232)

    Implement a first-in-first-out queue with push, pop, peek and empty, using
    only two stacks.

    Input:  push(1), push(2), peek(), pop(), empty()
    Output: 1 1 false
*/

#include <iostream>
#include <stack>
using namespace std;

// New elements go on the input stack; the output stack holds them in reversed (queue) order.
// Elements are moved only when the output stack is empty, so each operation is O(1) amortized
class MyQueue {
    stack<int> input, output;

    void moveIfNeeded() {
        if (output.empty()) {
            while (!input.empty()) {
                output.push(input.top());
                input.pop();
            }
        }
    }

public:
    void push(int x) {
        input.push(x);
    }

    int pop() {
        moveIfNeeded();
        int front = output.top();
        output.pop();
        return front;
    }

    int peek() {
        moveIfNeeded();
        return output.top();
    }

    bool empty() {
        return input.empty() && output.empty();
    }
};

int main() {
    MyQueue q;
    q.push(1);
    q.push(2);
    cout << q.peek() << " ";
    cout << q.pop() << " ";
    cout << boolalpha << q.empty() << endl;
    return 0;
}
