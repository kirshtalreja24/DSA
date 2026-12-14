#include <iostream>
#include <queue>
#include <stack>
#include <string>
#include <unordered_map>
using namespace std;

// Queue implemented with a fixed-size array
class Queue {
    int* arr;
    int qfront;
    int rear;
    int capacity;

public:
    Queue(int capacity) {
        this->capacity = capacity;
        arr = new int[capacity];
        qfront = 0;
        rear = 0;
    }

    ~Queue() {
        delete[] arr;
    }

    void enqueue(int num) {
        if (rear == capacity) {
            cout << "Queue is Full" << endl;
            return;
        }
        arr[rear++] = num;
    }

    int dequeue() {
        if (empty()) return -1;

        int ans = arr[qfront++];
        if (qfront == rear) {
            qfront = rear = 0;
        }
        return ans;
    }

    int front() {
        return empty() ? -1 : arr[qfront];
    }

    bool empty() {
        return qfront == rear;
    }
};

void printQueue(queue<int> q) {
    while (!q.empty()) {
        cout << q.front() << " ";
        q.pop();
    }
    cout << endl;
}

// Reverses the queue using recursion
void reverseQueue(queue<int>& q) {
    if (q.empty()) return;

    int front = q.front();
    q.pop();
    reverseQueue(q);
    q.push(front);
}

// Reverses the first k elements of the queue
void reverseFirstK(queue<int>& q, int k) {
    if (k > (int)q.size()) {
        cout << "k is greater than the queue size" << endl;
        return;
    }

    stack<int> st;
    for (int i = 0; i < k; i++) {
        st.push(q.front());
        q.pop();
    }

    while (!st.empty()) {
        q.push(st.top());
        st.pop();
    }

    int remaining = q.size() - k;
    while (remaining--) {
        q.push(q.front());
        q.pop();
    }
}

// For each prefix of the stream, appends the first non-repeating character ('#' if none)
string firstNonRepeating(const string& stream) {
    unordered_map<char, int> count;
    queue<char> q;
    string ans;

    for (char ch : stream) {
        count[ch]++;
        q.push(ch);

        while (!q.empty() && count[q.front()] > 1) {
            q.pop();
        }

        ans += q.empty() ? '#' : q.front();
    }
    return ans;
}

int main() {
    Queue myQueue(10);
    myQueue.enqueue(5);
    myQueue.enqueue(6);
    cout << "Dequeued: " << myQueue.dequeue() << endl;
    cout << "Front now: " << myQueue.front() << endl;

    queue<int> q;
    for (int x : {1, 2, 3, 4, 5}) q.push(x);
    cout << "Queue: ";
    printQueue(q);

    reverseFirstK(q, 3);
    cout << "First 3 reversed: ";
    printQueue(q);

    reverseQueue(q);
    cout << "Reversed: ";
    printQueue(q);

    cout << "First non-repeating in \"aabc\": " << firstNonRepeating("aabc") << endl;

    return 0;
}
