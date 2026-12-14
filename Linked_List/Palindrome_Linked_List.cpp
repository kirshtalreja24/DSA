#include <iostream>
#include <string>
using namespace std;

class Node {
public:
    char data;
    Node* next;

    Node(char val) {
        data = val;
        next = nullptr;
    }
};

class LinkedList {
    Node* head;

    // Returns a new list with the same values
    Node* copyList(Node* node) {
        Node* newHead = nullptr;
        Node* newTail = nullptr;

        while (node) {
            Node* n = new Node(node->data);
            if (!newHead) {
                newHead = newTail = n;
            } else {
                newTail->next = n;
                newTail = n;
            }
            node = node->next;
        }
        return newHead;
    }

    Node* reverse(Node* node) {
        Node* prev = nullptr;
        while (node) {
            Node* next = node->next;
            node->next = prev;
            prev = node;
            node = next;
        }
        return prev;
    }

    void freeList(Node* node) {
        while (node) {
            Node* next = node->next;
            delete node;
            node = next;
        }
    }

public:
    LinkedList() {
        head = nullptr;
    }

    ~LinkedList() {
        freeList(head);
    }

    void insertAtEnd(char val) {
        Node* n = new Node(val);
        if (!head) {
            head = n;
            return;
        }

        Node* temp = head;
        while (temp->next) temp = temp->next;
        temp->next = n;
    }

    void display() {
        for (Node* temp = head; temp; temp = temp->next) {
            cout << temp->data << " -> ";
        }
        cout << "NULL" << endl;
    }

    // Compares the list with a reversed copy of itself
    bool isPalindrome() {
        Node* reversed = reverse(copyList(head));

        bool result = true;
        for (Node *p1 = head, *p2 = reversed; p1 && p2; p1 = p1->next, p2 = p2->next) {
            if (p1->data != p2->data) {
                result = false;
                break;
            }
        }

        freeList(reversed);
        return result;
    }
};

int main() {
    string word;
    cout << "Enter a word: ";
    cin >> word;

    LinkedList list;
    for (char c : word) {
        list.insertAtEnd(c);
    }

    list.display();
    cout << (list.isPalindrome() ? "Palindrome" : "Not Palindrome") << endl;

    return 0;
}
