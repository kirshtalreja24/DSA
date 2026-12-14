/*
    Design Circular Deque (LeetCode 641)

    Design your implementation of a circular double-ended queue (deque) with a
    fixed capacity. Implement the MyCircularDeque class:

    - MyCircularDeque(int k): initializes the deque with a maximum size of k.
    - bool insertFront(int value): adds an item at the front of the deque.
      Returns true if the operation is successful, or false otherwise.
    - bool insertLast(int value): adds an item at the rear of the deque.
      Returns true if the operation is successful, or false otherwise.
    - bool deleteFront(): deletes an item from the front of the deque.
      Returns true if the operation is successful, or false otherwise.
    - bool deleteLast(): deletes an item from the rear of the deque.
      Returns true if the operation is successful, or false otherwise.
    - int getFront(): returns the front item of the deque, or -1 if the deque
      is empty.
    - int getRear(): returns the last item of the deque, or -1 if the deque is
      empty.
    - bool isEmpty(): returns true if the deque is empty, or false otherwise.
    - bool isFull(): returns true if the deque is full, or false otherwise.

    Constraints:
    - 1 <= k <= 1000
    - 0 <= value <= 1000
    - At most 2000 calls will be made to insertFront, insertLast, deleteFront,
      deleteLast, getFront, getRear, isEmpty and isFull.

    Input:  k = 3
            insertLast(1), insertLast(2), insertFront(3), insertFront(4),
            getRear(), isFull(), deleteLast(), insertFront(4), getFront()
    Output: true true true false 2 true true true 4
    Explanation: insertFront(4) fails the first time because the deque [3, 1, 2]
                 is full; after deleteLast() it succeeds and gives [4, 3, 1].

    Input:  k = 1
            isEmpty(), getFront(), getRear(), deleteFront(), insertFront(5),
            isFull(), insertLast(6), getRear(), deleteLast(), isEmpty()
    Output: true -1 -1 false true true false 5 true true

    Input:  k = 2
            insertLast(1), insertLast(2), deleteFront(), insertLast(3),
            getFront(), getRear(), deleteLast(), deleteLast(), deleteLast(),
            isEmpty()
    Output: true true true true 2 3 true true false true
    Explanation: 3 wraps around into the slot freed by 1; the third deleteLast()
                 fails because the deque is already empty.

    Input:  k = 4
            insertFront(1), insertFront(2), insertFront(3), getFront(),
            getRear(), deleteFront(), getFront(), insertLast(9), getRear(),
            isFull()
    Output: true true true 3 1 true 2 true 9 false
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
    cout << boolalpha;

    MyCircularDeque dq1(3);
    cout << dq1.insertLast(1) << " ";
    cout << dq1.insertLast(2) << " ";
    cout << dq1.insertFront(3) << " ";
    cout << dq1.insertFront(4) << " ";
    cout << dq1.getRear() << " ";
    cout << dq1.isFull() << " ";
    cout << dq1.deleteLast() << " ";
    cout << dq1.insertFront(4) << " ";
    cout << dq1.getFront() << endl;

    MyCircularDeque dq2(1);
    cout << dq2.isEmpty() << " ";
    cout << dq2.getFront() << " ";
    cout << dq2.getRear() << " ";
    cout << dq2.deleteFront() << " ";
    cout << dq2.insertFront(5) << " ";
    cout << dq2.isFull() << " ";
    cout << dq2.insertLast(6) << " ";
    cout << dq2.getRear() << " ";
    cout << dq2.deleteLast() << " ";
    cout << dq2.isEmpty() << endl;

    MyCircularDeque dq3(2);
    cout << dq3.insertLast(1) << " ";
    cout << dq3.insertLast(2) << " ";
    cout << dq3.deleteFront() << " ";
    cout << dq3.insertLast(3) << " ";
    cout << dq3.getFront() << " ";
    cout << dq3.getRear() << " ";
    cout << dq3.deleteLast() << " ";
    cout << dq3.deleteLast() << " ";
    cout << dq3.deleteLast() << " ";
    cout << dq3.isEmpty() << endl;

    MyCircularDeque dq4(4);
    cout << dq4.insertFront(1) << " ";
    cout << dq4.insertFront(2) << " ";
    cout << dq4.insertFront(3) << " ";
    cout << dq4.getFront() << " ";
    cout << dq4.getRear() << " ";
    cout << dq4.deleteFront() << " ";
    cout << dq4.getFront() << " ";
    cout << dq4.insertLast(9) << " ";
    cout << dq4.getRear() << " ";
    cout << dq4.isFull() << endl;
    return 0;
}
