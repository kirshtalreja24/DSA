#include <iostream>
#include <string>
using namespace std;

class Node {
public:
    string name;
    Node* next;

    Node(const string& n) {
        name = n;
        next = nullptr;
    }
};

class AirlineList {
    Node* head;

public:
    AirlineList() {
        head = nullptr;
    }

    ~AirlineList() {
        while (head) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    // Inserts a passenger keeping the list in alphabetical order
    void reserve(const string& name) {
        Node* newNode = new Node(name);

        if (head == nullptr || name < head->name) {
            newNode->next = head;
            head = newNode;
        } else {
            Node* temp = head;
            while (temp->next != nullptr && temp->next->name < name) {
                temp = temp->next;
            }
            newNode->next = temp->next;
            temp->next = newNode;
        }

        cout << "Ticket reserved" << endl;
    }

    // Removes a passenger's reservation
    void cancel(const string& name) {
        Node* temp = head;
        Node* prev = nullptr;

        while (temp != nullptr && temp->name != name) {
            prev = temp;
            temp = temp->next;
        }

        if (temp == nullptr) {
            cout << "Not found" << endl;
            return;
        }

        if (prev == nullptr) {
            head = head->next;
        } else {
            prev->next = temp->next;
        }

        delete temp;
        cout << "Reservation cancelled" << endl;
    }

    // Checks whether a passenger has a reservation
    void check(const string& name) {
        for (Node* temp = head; temp != nullptr; temp = temp->next) {
            if (temp->name == name) {
                cout << name << " has a reservation" << endl;
                return;
            }
        }
        cout << name << " does NOT have a reservation" << endl;
    }

    void display() {
        if (head == nullptr) {
            cout << "No passengers" << endl;
            return;
        }

        cout << "Passengers: ";
        for (Node* temp = head; temp != nullptr; temp = temp->next) {
            cout << temp->name;
            if (temp->next != nullptr) cout << " -> ";
        }
        cout << endl;
    }
};

int main() {
    AirlineList list;
    int choice;
    string name;

    do {
        cout << "\n1. Reserve\n2. Cancel\n3. Check\n4. Display\n0. Exit\n";
        cout << "Enter choice: ";
        if (!(cin >> choice)) break;

        switch (choice) {
            case 1:
                cout << "Enter name: ";
                cin >> name;
                list.reserve(name);
                break;
            case 2:
                cout << "Enter name: ";
                cin >> name;
                list.cancel(name);
                break;
            case 3:
                cout << "Enter name: ";
                cin >> name;
                list.check(name);
                break;
            case 4:
                list.display();
                break;
            case 0:
                cout << "Exiting..." << endl;
                break;
            default:
                cout << "Invalid choice" << endl;
        }
    } while (choice != 0);

    return 0;
}
