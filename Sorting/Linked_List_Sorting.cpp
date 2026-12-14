#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* next;

    Node(int val) {
        data = val;
        next = nullptr;
    }
};

class List {
public:
    Node* head;
    Node* tail;

    List() {
        head = nullptr;
        tail = nullptr;
    }

    ~List() {
        while (head) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    // Appends a value at the end
    void insert(int val) {
        Node* newNode = new Node(val);
        if (head == nullptr) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
    }

    void display() {
        for (Node* temp = head; temp != nullptr; temp = temp->next) {
            cout << temp->data << " ";
        }
        cout << endl;
    }

    // Bubble sort by swapping node data
    void bubbleSort() {
        if (!head) return;

        bool swapped;
        do {
            swapped = false;
            for (Node* curr = head; curr->next; curr = curr->next) {
                if (curr->data > curr->next->data) {
                    swap(curr->data, curr->next->data);
                    swapped = true;
                }
            }
        } while (swapped);
    }

    // Selection sort by swapping node data
    void selectionSort() {
        for (Node* curr = head; curr; curr = curr->next) {
            Node* minNode = curr;
            for (Node* temp = curr->next; temp; temp = temp->next) {
                if (temp->data < minNode->data) {
                    minNode = temp;
                }
            }
            swap(curr->data, minNode->data);
        }
    }

    // Insertion sort by relinking nodes into a new sorted list
    void insertionSort() {
        Node* sorted = nullptr;
        Node* curr = head;

        while (curr) {
            Node* nextNode = curr->next;

            if (sorted == nullptr || curr->data <= sorted->data) {
                curr->next = sorted;
                sorted = curr;
            } else {
                Node* temp = sorted;
                while (temp->next && temp->next->data < curr->data) {
                    temp = temp->next;
                }
                curr->next = temp->next;
                temp->next = curr;
            }
            curr = nextNode;
        }

        head = sorted;
        updateTail();
    }

    // Radix sort (non-negative values) using one bucket list per digit
    void radixSort() {
        if (!head || !head->next) return;

        int maxVal = getMaxValue();
        for (int pos = 1; maxVal / pos > 0; pos *= 10) {
            head = countSortByDigit(pos);
        }
        updateTail();
    }

private:
    int getMaxValue() {
        int maxVal = head->data;
        for (Node* temp = head; temp; temp = temp->next) {
            if (temp->data > maxVal) maxVal = temp->data;
        }
        return maxVal;
    }

    // Distributes nodes into 10 buckets by digit and joins them back in order
    Node* countSortByDigit(int pos) {
        Node* bucketHead[10] = {nullptr};
        Node* bucketTail[10] = {nullptr};

        for (Node* curr = head; curr; curr = curr->next) {
            int digit = (curr->data / pos) % 10;
            if (!bucketHead[digit]) {
                bucketHead[digit] = bucketTail[digit] = curr;
            } else {
                bucketTail[digit]->next = curr;
                bucketTail[digit] = curr;
            }
        }

        Node* newHead = nullptr;
        Node* newTail = nullptr;
        for (int i = 0; i < 10; i++) {
            if (!bucketHead[i]) continue;
            if (!newHead) {
                newHead = bucketHead[i];
            } else {
                newTail->next = bucketHead[i];
            }
            newTail = bucketTail[i];
        }
        if (newTail) newTail->next = nullptr;

        return newHead;
    }

    void updateTail() {
        tail = head;
        while (tail && tail->next) tail = tail->next;
    }
};

int main() {
    List l1;
    for (int x : {9, 6, 1, 2, 3}) l1.insert(x);
    cout << "Original: ";
    l1.display();
    l1.insertionSort();
    cout << "Insertion sort: ";
    l1.display();

    List l2;
    for (int x : {5, 4, 3, 2, 1}) l2.insert(x);
    l2.bubbleSort();
    cout << "Bubble sort: ";
    l2.display();

    List l3;
    for (int x : {7, 3, 9, 1}) l3.insert(x);
    l3.selectionSort();
    cout << "Selection sort: ";
    l3.display();

    List l4;
    for (int x : {170, 45, 75, 90, 802, 24, 2, 66}) l4.insert(x);
    l4.radixSort();
    cout << "Radix sort: ";
    l4.display();

    return 0;
}
