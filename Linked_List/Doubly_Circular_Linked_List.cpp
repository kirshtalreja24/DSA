#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* next;
    Node* prev;

    Node(int val) {
        data = val;
        next = nullptr;
        prev = nullptr;
    }
};

class DoublyCircularLL {
    Node* head;
    Node* tail;

public:
    DoublyCircularLL() {
        head = nullptr;
        tail = nullptr;
    }

    ~DoublyCircularLL() {
        while (head) deleteHead();
    }

    void insertAtEnd(int val) {
        Node* newNode = new Node(val);

        if (head == nullptr) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        tail->next = head;
        head->prev = tail;
    }

    void insertAtHead(int val) {
        if (head == nullptr) {
            insertAtEnd(val);
            return;
        }

        Node* newNode = new Node(val);
        newNode->next = head;
        newNode->prev = tail;
        head->prev = newNode;
        tail->next = newNode;
        head = newNode;
    }

    int getLength() {
        if (head == nullptr) return 0;

        int count = 1;
        for (Node* temp = head->next; temp != head; temp = temp->next) {
            count++;
        }
        return count;
    }

    // Inserts val so that it becomes the node at position pos (1-based)
    void insertAtPos(int pos, int val) {
        int length = getLength();
        if (pos < 1 || pos > length + 1) {
            cout << "Position out of bound" << endl;
            return;
        }
        if (pos == 1) {
            insertAtHead(val);
            return;
        }
        if (pos == length + 1) {
            insertAtEnd(val);
            return;
        }

        Node* curr = head;
        for (int i = 1; i < pos; i++) {
            curr = curr->next;
        }

        Node* newNode = new Node(val);
        newNode->next = curr;
        newNode->prev = curr->prev;
        curr->prev->next = newNode;
        curr->prev = newNode;
    }

    void deleteHead() {
        if (head == nullptr) return;

        if (head == tail) {
            delete head;
            head = tail = nullptr;
            return;
        }

        Node* temp = head;
        head = head->next;
        head->prev = tail;
        tail->next = head;
        delete temp;
    }

    void deleteTail() {
        if (head == nullptr) return;

        if (head == tail) {
            deleteHead();
            return;
        }

        Node* temp = tail;
        tail = tail->prev;
        tail->next = head;
        head->prev = tail;
        delete temp;
    }

    // Deletes the node at position pos (1-based)
    void deleteAtPos(int pos) {
        int length = getLength();
        if (pos < 1 || pos > length) {
            cout << "Position out of bound" << endl;
            return;
        }
        if (pos == 1) {
            deleteHead();
            return;
        }
        if (pos == length) {
            deleteTail();
            return;
        }

        Node* curr = head;
        for (int i = 1; i < pos; i++) {
            curr = curr->next;
        }
        curr->prev->next = curr->next;
        curr->next->prev = curr->prev;
        delete curr;
    }

    void display() {
        if (head == nullptr) {
            cout << "List is empty" << endl;
            return;
        }

        Node* temp = head;
        do {
            cout << temp->data << " ";
            temp = temp->next;
        } while (temp != head);
        cout << endl;
    }
};

int main() {
    DoublyCircularLL list;
    list.insertAtEnd(1);
    list.insertAtEnd(2);
    list.insertAtEnd(3);
    list.insertAtEnd(4);
    list.display();

    list.insertAtHead(6);
    list.display();

    list.insertAtPos(5, 8);
    list.display();

    list.deleteAtPos(6);
    list.display();

    list.deleteHead();
    list.deleteTail();
    list.display();

    return 0;
}
