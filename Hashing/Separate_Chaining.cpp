#include <iostream>
using namespace std;

class HashNode {
public:
    int value;
    HashNode* next;

    HashNode(int val) {
        value = val;
        next = nullptr;
    }
};

// Hash table that stores colliding values in a linked list per bucket
class HashMap {
    static const int TABLE_SIZE = 10;
    HashNode* table[TABLE_SIZE];

    int hash(int value) {
        return value % TABLE_SIZE;
    }

public:
    HashMap() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            table[i] = nullptr;
        }
    }

    ~HashMap() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            HashNode* entry = table[i];
            while (entry) {
                HashNode* next = entry->next;
                delete entry;
                entry = next;
            }
        }
    }

    // Appends the value to the end of its bucket
    void insert(int value) {
        int index = hash(value);
        HashNode* newNode = new HashNode(value);

        if (table[index] == nullptr) {
            table[index] = newNode;
            return;
        }

        HashNode* temp = table[index];
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = newNode;
    }

    void remove(int value) {
        int index = hash(value);
        HashNode* entry = table[index];
        HashNode* prev = nullptr;

        while (entry != nullptr) {
            if (entry->value == value) {
                if (prev == nullptr) {
                    table[index] = entry->next;
                } else {
                    prev->next = entry->next;
                }
                delete entry;
                cout << "Value " << value << " deleted" << endl;
                return;
            }
            prev = entry;
            entry = entry->next;
        }

        cout << "Value " << value << " not found" << endl;
    }

    void display() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << "Bucket " << i << ": ";
            for (HashNode* entry = table[i]; entry != nullptr; entry = entry->next) {
                cout << entry->value << " -> ";
            }
            cout << "nullptr" << endl;
        }
    }
};

int main() {
    HashMap map;

    for (int x : {70, 50, 85, 92, 73, 101, 76}) {
        map.insert(x);
    }

    cout << "Hash table:" << endl;
    map.display();

    cout << endl;
    map.remove(85);
    map.remove(70);
    map.remove(100);

    cout << "\nUpdated hash table:" << endl;
    map.display();

    return 0;
}
