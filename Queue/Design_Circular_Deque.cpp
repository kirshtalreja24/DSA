/*
    Design Circular Deque (LeetCode 641)

    Implement a double-ended queue with a fixed capacity k that supports
    insertFront, insertLast, deleteFront, deleteLast, getFront, getRear,
    isEmpty and isFull.

    Input:  k = 3
            insertLast(1), insertLast(2), insertFront(3), insertFront(4),
            getRear(), isFull(), deleteLast(), insertFront(4), getFront()
    Output: true true true false 2 true true true 4
*/

#include <iostream>
#include <vector>
using namespace std;

// Circular array: front is the index of the first element, size is the number of elements
class MyCircularDeque {
    vector<int> data;
    int front;
    int size;
    int capacity;

public:
    MyCircularDeque(int k) : data(k), front(0), size(0), capacity(k) {}

    bool insertFront(int value) {
        if (isFull()) return false;
        front = (front - 1 + capacity) % capacity;
        data[front] = value;
        size++;
        return true;
    }

    bool insertLast(int value) {
        if (isFull()) return false;
        data[(front + size) % capacity] = value;
        size++;
        return true;
    }

    bool deleteFront() {
        if (isEmpty()) return false;
        front = (front + 1) % capacity;
        size--;
        return true;
    }

    bool deleteLast() {
        if (isEmpty()) return false;
        size--;
        return true;
    }

    int getFront() {
        return isEmpty() ? -1 : data[front];
    }

    int getRear() {
        return isEmpty() ? -1 : data[(front + size - 1) % capacity];
    }

    bool isEmpty() {
        return size == 0;
    }

    bool isFull() {
        return size == capacity;
    }
};

int main() {
    MyCircularDeque dq(3);
    cout << boolalpha;
    cout << dq.insertLast(1) << " ";
    cout << dq.insertLast(2) << " ";
    cout << dq.insertFront(3) << " ";
    cout << dq.insertFront(4) << " ";
    cout << dq.getRear() << " ";
    cout << dq.isFull() << " ";
    cout << dq.deleteLast() << " ";
    cout << dq.insertFront(4) << " ";
    cout << dq.getFront() << endl;
    return 0;
}
