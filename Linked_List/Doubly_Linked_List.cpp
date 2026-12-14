#include <iostream>
#include <vector>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node* back;

    Node(int data, Node* next = nullptr, Node* back = nullptr) {
        this->data = data;
        this->next = next;
        this->back = back;
    }
};

// Builds a doubly linked list from an array
Node* convertArrToDLL(const vector<int>& arr) {
    if (arr.empty()) return nullptr;

    Node* head = new Node(arr[0]);
    Node* prev = head;
    for (int i = 1; i < (int)arr.size(); i++) {
        Node* temp = new Node(arr[i], nullptr, prev);
        prev->next = temp;
        prev = temp;
    }
    return head;
}

void printDLL(Node* head) {
    for (Node* temp = head; temp; temp = temp->next) {
        cout << temp->data << " ";
    }
    cout << endl;
}

Node* deleteHead(Node* head) {
    if (head == nullptr) return nullptr;

    Node* newHead = head->next;
    if (newHead) newHead->back = nullptr;
    delete head;
    return newHead;
}

Node* deleteTail(Node* head) {
    if (head == nullptr || head->next == nullptr) {
        delete head;
        return nullptr;
    }

    Node* tail = head;
    while (tail->next != nullptr) {
        tail = tail->next;
    }
    tail->back->next = nullptr;
    delete tail;
    return head;
}

// Deletes the kth node (1-based)
Node* deleteKth(Node* head, int k) {
    Node* temp = head;
    for (int count = 1; temp && count < k; count++) {
        temp = temp->next;
    }

    if (temp == nullptr) {
        cout << "Kth node not found" << endl;
        return head;
    }

    Node* prev = temp->back;
    Node* front = temp->next;

    if (prev == nullptr) return deleteHead(head);
    if (front == nullptr) return deleteTail(head);

    prev->next = front;
    front->back = prev;
    delete temp;
    return head;
}

// Deletes a given node (must not be the head)
void deleteNode(Node* temp) {
    Node* prev = temp->back;
    Node* front = temp->next;

    prev->next = front;
    if (front) front->back = prev;
    delete temp;
}

Node* insertBeforeHead(Node* head, int val) {
    Node* newNode = new Node(val, head, nullptr);
    if (head) head->back = newNode;
    return newNode;
}

Node* insertBeforeTail(Node* head, int val) {
    if (head == nullptr || head->next == nullptr) {
        return insertBeforeHead(head, val);
    }

    Node* tail = head;
    while (tail->next != nullptr) {
        tail = tail->next;
    }
    Node* prev = tail->back;
    Node* newNode = new Node(val, tail, prev);
    prev->next = newNode;
    tail->back = newNode;
    return head;
}

// Inserts val just before the kth node (1-based)
Node* insertBeforeKth(Node* head, int val, int k) {
    if (k == 1) return insertBeforeHead(head, val);

    Node* temp = head;
    for (int count = 1; temp && count < k; count++) {
        temp = temp->next;
    }
    if (temp == nullptr) {
        cout << "Kth node not found" << endl;
        return head;
    }

    Node* prev = temp->back;
    Node* newNode = new Node(val, temp, prev);
    prev->next = newNode;
    temp->back = newNode;
    return head;
}

// Inserts val just before a given node (must not be the head)
void insertBeforeNode(Node* node, int val) {
    Node* prev = node->back;
    Node* newNode = new Node(val, node, prev);
    prev->next = newNode;
    node->back = newNode;
}

// Reverses the list by swapping next and back of every node
Node* reverseDLL(Node* head) {
    if (head == nullptr || head->next == nullptr) return head;

    Node* last = nullptr;
    Node* curr = head;
    while (curr != nullptr) {
        last = curr->back;
        curr->back = curr->next;
        curr->next = last;
        curr = curr->back;
    }
    return last->back;
}

// Sorts a list of 0s, 1s and 2s by splitting it into three lists and joining them
Node* sort012(Node* head) {
    Node zeroHead(-1), oneHead(-1), twoHead(-1);
    Node* zero = &zeroHead;
    Node* one = &oneHead;
    Node* two = &twoHead;

    for (Node* temp = head; temp; temp = temp->next) {
        if (temp->data == 0) {
            zero->next = temp;
            zero = temp;
        } else if (temp->data == 1) {
            one->next = temp;
            one = temp;
        } else {
            two->next = temp;
            two = temp;
        }
    }

    zero->next = oneHead.next ? oneHead.next : twoHead.next;
    one->next = twoHead.next;
    two->next = nullptr;

    Node* newHead = zeroHead.next;
    Node* prev = nullptr;
    for (Node* temp = newHead; temp; temp = temp->next) {
        temp->back = prev;
        prev = temp;
    }
    return newHead;
}

// Swaps every two adjacent nodes' values: 1 2 3 4 -> 2 1 4 3
Node* swapPairs(Node* head) {
    for (Node* curr = head; curr && curr->next; curr = curr->next->next) {
        swap(curr->data, curr->next->data);
    }
    return head;
}

void freeDLL(Node* head) {
    while (head) head = deleteHead(head);
}

int main() {
    Node* head = convertArrToDLL({1, 2, 3, 4, 5, 6});
    printDLL(head);

    head = insertBeforeHead(head, 0);
    head = insertBeforeTail(head, 55);
    head = insertBeforeKth(head, 99, 3);
    printDLL(head);

    head = deleteHead(head);
    head = deleteTail(head);
    head = deleteKth(head, 2);
    printDLL(head);

    head = reverseDLL(head);
    cout << "Reversed: ";
    printDLL(head);

    head = swapPairs(head);
    cout << "Swapped pairs: ";
    printDLL(head);
    freeDLL(head);

    Node* list012 = convertArrToDLL({2, 0, 1, 2, 0, 1});
    list012 = sort012(list012);
    cout << "Sorted 0s, 1s, 2s: ";
    printDLL(list012);
    freeDLL(list012);

    return 0;
}
