#include <iostream>
#include <string>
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

    // Merge sort by relinking nodes: O(n log n), the best general sort for linked lists
    void mergeSort() {
        head = mergeSort(head);
        updateTail();
    }

    // Quick sort by splitting nodes into less / equal / greater lists around the head as pivot
    void quickSort() {
        head = quickSort(head);
        updateTail();
    }

    // Counting sort (non-negative values) by counting each value and rewriting node data
    void countSort() {
        if (!head) return;

        int maxVal = getMaxValue();
        int* count = new int[maxVal + 1]();
        for (Node* curr = head; curr; curr = curr->next) {
            count[curr->data]++;
        }

        Node* curr = head;
        for (int val = 0; val <= maxVal; val++) {
            while (count[val]-- > 0) {
                curr->data = val;
                curr = curr->next;
            }
        }
        delete[] count;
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
    // Returns the last node of the first half (slow / fast pointers)
    Node* getMiddle(Node* node) {
        Node* slow = node;
        Node* fast = node->next;
        while (fast && fast->next) {
            slow = slow->next;
            fast = fast->next->next;
        }
        return slow;
    }

    // Merges two sorted lists into one sorted list
    Node* mergeLists(Node* a, Node* b) {
        Node dummy(0);
        Node* tailPtr = &dummy;

        while (a && b) {
            if (a->data <= b->data) {
                tailPtr->next = a;
                a = a->next;
            } else {
                tailPtr->next = b;
                b = b->next;
            }
            tailPtr = tailPtr->next;
        }
        tailPtr->next = a ? a : b;
        return dummy.next;
    }

    // Splits the list at the middle, sorts both halves and merges them
    Node* mergeSort(Node* node) {
        if (!node || !node->next) return node;

        Node* middle = getMiddle(node);
        Node* right = middle->next;
        middle->next = nullptr;

        return mergeLists(mergeSort(node), mergeSort(right));
    }

    // Appends node to the list given by (first, last)
    void append(Node*& first, Node*& last, Node* node) {
        node->next = nullptr;
        if (!first) first = last = node;
        else {
            last->next = node;
            last = node;
        }
    }

    // Partitions around the first node, sorts the less and greater parts, then joins all three
    Node* quickSort(Node* node) {
        if (!node || !node->next) return node;

        int pivot = node->data;
        Node *lessHead = nullptr, *lessTail = nullptr;
        Node *equalHead = nullptr, *equalTail = nullptr;
        Node *greaterHead = nullptr, *greaterTail = nullptr;

        while (node) {
            Node* next = node->next;
            if (node->data < pivot) append(lessHead, lessTail, node);
            else if (node->data == pivot) append(equalHead, equalTail, node);
            else append(greaterHead, greaterTail, node);
            node = next;
        }

        lessHead = quickSort(lessHead);
        greaterHead = quickSort(greaterHead);

        equalTail->next = greaterHead;
        if (!lessHead) return equalHead;

        Node* lessLast = lessHead;
        while (lessLast->next) lessLast = lessLast->next;
        lessLast->next = equalHead;
        return lessHead;
    }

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

// Builds a fresh list from the same input, sorts it with the given method and prints it
void runSort(const string& name, void (List::*sortMethod)()) {
    List list;
    for (int x : {170, 45, 75, 90, 802, 24, 2, 66, 45}) list.insert(x);

    (list.*sortMethod)();
    cout << name << ": ";
    list.display();
}

int main() {
    List original;
    for (int x : {170, 45, 75, 90, 802, 24, 2, 66, 45}) original.insert(x);
    cout << "Original      : ";
    original.display();

    runSort("Bubble sort   ", &List::bubbleSort);
    runSort("Selection sort", &List::selectionSort);
    runSort("Insertion sort", &List::insertionSort);
    runSort("Merge sort    ", &List::mergeSort);
    runSort("Quick sort    ", &List::quickSort);
    runSort("Counting sort ", &List::countSort);
    runSort("Radix sort    ", &List::radixSort);

    return 0;
}
