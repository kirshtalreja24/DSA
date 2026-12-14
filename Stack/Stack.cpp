#include <iostream>
#include <stack>
#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>
using namespace std;

// Stack implemented with a fixed-size array
class Stack {
    int* arr;
    int topIndex;
    int capacity;

public:
    Stack(int capacity) {
        this->capacity = capacity;
        arr = new int[capacity];
        topIndex = -1;
    }

    ~Stack() {
        delete[] arr;
    }

    void push(int element) {
        if (topIndex == capacity - 1) {
            cout << "Stack Overflow" << endl;
            return;
        }
        arr[++topIndex] = element;
    }

    void pop() {
        if (empty()) {
            cout << "Stack Underflow" << endl;
            return;
        }
        topIndex--;
    }

    int peek() {
        if (empty()) {
            cout << "Stack Empty" << endl;
            return -1;
        }
        return arr[topIndex];
    }

    bool empty() {
        return topIndex < 0;
    }
};

// For each value in nums1, returns the next greater element to its right in nums2
vector<int> nextGreaterElement(const vector<int>& nums1, const vector<int>& nums2) {
    unordered_map<int, int> nextGreater;
    stack<int> st;

    for (int num : nums2) {
        while (!st.empty() && num > st.top()) {
            nextGreater[st.top()] = num;
            st.pop();
        }
        st.push(num);
    }

    vector<int> result;
    for (int num : nums1) {
        result.push_back(nextGreater.count(num) ? nextGreater[num] : -1);
    }
    return result;
}

// Returns the next smaller element to the right of each element (-1 if none)
vector<int> nextSmaller(const vector<int>& arr) {
    stack<int> st;
    vector<int> result(arr.size());

    for (int i = arr.size() - 1; i >= 0; i--) {
        while (!st.empty() && st.top() >= arr[i]) {
            st.pop();
        }
        result[i] = st.empty() ? -1 : st.top();
        st.push(arr[i]);
    }
    return result;
}

// Returns the previous smaller element to the left of each element (-1 if none)
vector<int> previousSmaller(const vector<int>& arr) {
    stack<int> st;
    vector<int> result(arr.size());

    for (int i = 0; i < (int)arr.size(); i++) {
        while (!st.empty() && st.top() >= arr[i]) {
            st.pop();
        }
        result[i] = st.empty() ? -1 : st.top();
        st.push(arr[i]);
    }
    return result;
}

// Removes the middle element of the stack using recursion
void deleteMiddle(stack<int>& st, int count, int size) {
    if (count == size / 2) {
        st.pop();
        return;
    }

    int top = st.top();
    st.pop();
    deleteMiddle(st, count + 1, size);
    st.push(top);
}

// Checks whether the brackets in s are balanced
bool isValidParentheses(const string& s) {
    stack<char> st;

    for (char c : s) {
        if (c == '(' || c == '{' || c == '[') {
            st.push(c);
            continue;
        }

        if (st.empty()) return false;

        char top = st.top();
        st.pop();
        if ((c == ')' && top != '(') || (c == '}' && top != '{') || (c == ']' && top != '[')) {
            return false;
        }
    }
    return st.empty();
}

// Pushes el to the bottom of the stack
void insertAtBottom(stack<int>& st, int el) {
    if (st.empty()) {
        st.push(el);
        return;
    }

    int top = st.top();
    st.pop();
    insertAtBottom(st, el);
    st.push(top);
}

// Reverses the stack using recursion
void reverseStack(stack<int>& st) {
    if (st.empty()) return;

    int top = st.top();
    st.pop();
    reverseStack(st);
    insertAtBottom(st, top);
}

// Inserts num into a sorted stack (largest on top)
void insertSorted(stack<int>& st, int num) {
    if (st.empty() || st.top() < num) {
        st.push(num);
        return;
    }

    int top = st.top();
    st.pop();
    insertSorted(st, num);
    st.push(top);
}

// Sorts the stack so the largest element is on top
void sortStack(stack<int>& st) {
    if (st.empty()) return;

    int top = st.top();
    st.pop();
    sortStack(st);
    insertSorted(st, top);
}

int precedence(char ch) {
    if (ch == '^') return 3;
    if (ch == '*' || ch == '/') return 2;
    if (ch == '+' || ch == '-') return 1;
    return -1;
}

bool isOperand(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9');
}

// Converts an infix expression to postfix
string infixToPostfix(const string& s) {
    string postfix;
    stack<char> st;

    for (char c : s) {
        if (isOperand(c)) {
            postfix += c;
        } else if (c == '(') {
            st.push(c);
        } else if (c == ')') {
            while (!st.empty() && st.top() != '(') {
                postfix += st.top();
                st.pop();
            }
            if (!st.empty()) st.pop();
        } else {
            while (!st.empty() && precedence(st.top()) >= precedence(c)) {
                postfix += st.top();
                st.pop();
            }
            st.push(c);
        }
    }

    while (!st.empty()) {
        postfix += st.top();
        st.pop();
    }
    return postfix;
}

// Converts an infix expression to prefix: reverse, swap brackets, convert, reverse
string infixToPrefix(string s) {
    reverse(s.begin(), s.end());
    for (char& c : s) {
        if (c == '(') c = ')';
        else if (c == ')') c = '(';
    }

    string prefix;
    stack<char> st;

    for (char c : s) {
        if (isOperand(c)) {
            prefix += c;
        } else if (c == '(') {
            st.push(c);
        } else if (c == ')') {
            while (!st.empty() && st.top() != '(') {
                prefix += st.top();
                st.pop();
            }
            if (!st.empty()) st.pop();
        } else {
            while (!st.empty() && precedence(st.top()) > precedence(c)) {
                prefix += st.top();
                st.pop();
            }
            st.push(c);
        }
    }

    while (!st.empty()) {
        prefix += st.top();
        st.pop();
    }

    reverse(prefix.begin(), prefix.end());
    return prefix;
}

void printStack(stack<int> st) {
    while (!st.empty()) {
        cout << st.top() << " ";
        st.pop();
    }
    cout << endl;
}

void printVector(const vector<int>& v) {
    for (int x : v) cout << x << " ";
    cout << endl;
}

int main() {
    Stack s(5);
    s.push(10);
    s.push(20);
    s.push(30);
    s.pop();
    cout << "Top of array stack: " << s.peek() << endl;

    cout << "Next greater: ";
    printVector(nextGreaterElement({4, 1, 2}, {1, 3, 4, 2}));

    vector<int> arr = {4, 8, 5, 2, 25};
    cout << "Next smaller: ";
    printVector(nextSmaller(arr));
    cout << "Previous smaller: ";
    printVector(previousSmaller(arr));

    stack<int> st;
    for (int x : {3, 1, 4, 1, 5}) st.push(x);
    cout << "Stack (top first): ";
    printStack(st);

    reverseStack(st);
    cout << "Reversed: ";
    printStack(st);

    sortStack(st);
    cout << "Sorted: ";
    printStack(st);

    deleteMiddle(st, 0, st.size());
    cout << "Middle deleted: ";
    printStack(st);

    cout << "Is \"{[()]}\" valid? " << (isValidParentheses("{[()]}") ? "Yes" : "No") << endl;

    string infix = "((A+B)-C*(D/E))+F";
    cout << "Postfix: " << infixToPostfix(infix) << endl;
    cout << "Prefix: " << infixToPrefix(infix) << endl;

    return 0;
}
