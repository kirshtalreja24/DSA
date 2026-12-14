#include <iostream>
#include <vector>
using namespace std;

struct Node {
    int data;
    Node* next;

    Node(int data, Node* next = nullptr) {
        this->data = data;
        this->next = next;
    }
};

// Builds a linked list from an array
Node* convertArrToLL(const vector<int>& arr) {
    if (arr.empty()) return nullptr;

    Node* head = new Node(arr[0]);
    Node* mover = head;
    for (int i = 1; i < (int)arr.size(); i++) {
        mover->next = new Node(arr[i]);
        mover = mover->next;
    }
    return head;
}

void printLL(Node* head) {
    for (Node* temp = head; temp; temp = temp->next) {
        cout << temp->data << " ";
    }
    cout << endl;
}

// Returns true if val is present in the list
bool findElement(Node* head, int val) {
    for (Node* temp = head; temp; temp = temp->next) {
        if (temp->data == val) return true;
    }
    return false;
}

int lengthOfLL(Node* head) {
    int count = 0;
    for (Node* temp = head; temp; temp = temp->next) {
        count++;
    }
    return count;
}

Node* deleteHead(Node* head) {
    if (head == nullptr) return nullptr;

    Node* temp = head;
    head = head->next;
    delete temp;
    return head;
}

Node* deleteTail(Node* head) {
    if (head == nullptr || head->next == nullptr) {
        delete head;
        return nullptr;
    }

    Node* temp = head;
    while (temp->next->next != nullptr) {
        temp = temp->next;
    }
    delete temp->next;
    temp->next = nullptr;
    return head;
}

// Deletes the kth node (1-based)
Node* deleteKth(Node* head, int k) {
    if (head == nullptr) return nullptr;
    if (k == 1) return deleteHead(head);

    int count = 0;
    Node* temp = head;
    Node* prev = nullptr;
    while (temp) {
        count++;
        if (count == k) {
            prev->next = temp->next;
            delete temp;
            break;
        }
        prev = temp;
        temp = temp->next;
    }
    return head;
}

// Deletes the first node with value el
Node* deleteValue(Node* head, int el) {
    if (head == nullptr) return nullptr;
    if (head->data == el) return deleteHead(head);

    Node* temp = head;
    Node* prev = nullptr;
    while (temp) {
        if (temp->data == el) {
            prev->next = temp->next;
            delete temp;
            break;
        }
        prev = temp;
        temp = temp->next;
    }
    return head;
}

Node* insertHead(Node* head, int val) {
    return new Node(val, head);
}

Node* insertTail(Node* head, int val) {
    if (head == nullptr) return new Node(val);

    Node* temp = head;
    while (temp->next != nullptr) {
        temp = temp->next;
    }
    temp->next = new Node(val);
    return head;
}

// Inserts val so that it becomes the kth node (1-based)
Node* insertKth(Node* head, int k, int val) {
    if (head == nullptr || k == 1) return new Node(val, head);

    int count = 0;
    for (Node* temp = head; temp; temp = temp->next) {
        count++;
        if (count == k - 1) {
            temp->next = new Node(val, temp->next);
            break;
        }
    }
    return head;
}

// Inserts val just before the first node with value el
Node* insertBeforeValue(Node* head, int el, int val) {
    if (head == nullptr) return nullptr;
    if (head->data == el) return new Node(val, head);

    for (Node* temp = head; temp->next; temp = temp->next) {
        if (temp->next->data == el) {
            temp->next = new Node(val, temp->next);
            return head;
        }
    }

    cout << "Value not found" << endl;
    return head;
}

// Reverses the list iteratively
Node* reverseLL(Node* head) {
    Node* prev = nullptr;
    Node* curr = head;

    while (curr != nullptr) {
        Node* front = curr->next;
        curr->next = prev;
        prev = curr;
        curr = front;
    }
    return prev;
}

void freeLL(Node* head) {
    while (head) head = deleteHead(head);
}

int main() {
    Node* head = convertArrToLL({2, 3, 4, 5, 6});
    printLL(head);

    head = insertHead(head, 1);
    head = insertTail(head, 7);
    head = insertKth(head, 3, 99);
    head = insertBeforeValue(head, 6, 10);
    printLL(head);

    head = deleteHead(head);
    head = deleteTail(head);
    head = deleteKth(head, 2);
    head = deleteValue(head, 10);
    printLL(head);

    cout << "Length: " << lengthOfLL(head) << endl;
    cout << "Contains 4? " << (findElement(head, 4) ? "Yes" : "No") << endl;

    head = reverseLL(head);
    cout << "Reversed: ";
    printLL(head);

    freeLL(head);
    return 0;
}
