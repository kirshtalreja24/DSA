#include <iostream>
using namespace std;

// Open addressing hash table where the probe step comes from a second hash
class HashTable {
    int* table;
    int size;
    int count;

    int hash1(int key) {
        return key % size;
    }

    int hash2(int key) {
        return 1 + (key % (size - 1));
    }

public:
    HashTable(int tableSize) {
        size = tableSize;
        count = 0;
        table = new int[size];
        for (int i = 0; i < size; i++) {
            table[i] = -1;
        }
    }

    ~HashTable() {
        delete[] table;
    }

    // Probes index, index + step, index + 2*step, ...
    void insert(int key) {
        if (count == size) {
            cout << "Hash table is full, cannot insert " << key << endl;
            return;
        }

        int index = hash1(key);
        int step = hash2(key);

        for (int i = 0; i < size; i++) {
            int probe = (index + i * step) % size;
            if (table[probe] == -1) {
                table[probe] = key;
                count++;
                return;
            }
        }

        cout << "No available slot for key " << key << endl;
    }

    bool search(int key) {
        int index = hash1(key);
        int step = hash2(key);

        for (int i = 0; i < size; i++) {
            int probe = (index + i * step) % size;
            if (table[probe] == -1) return false;
            if (table[probe] == key) return true;
        }
        return false;
    }

    void display() {
        for (int i = 0; i < size; i++) {
            cout << "Index " << i << ": ";
            if (table[i] == -1) {
                cout << "Empty" << endl;
            } else {
                cout << table[i] << endl;
            }
        }
    }
};

int main() {
    HashTable ht(7);

    for (int x : {10, 20, 15, 7, 30}) {
        ht.insert(x);
    }

    ht.display();

    cout << "\nSearch 15: " << (ht.search(15) ? "Found" : "Not Found") << endl;
    cout << "Search 25: " << (ht.search(25) ? "Found" : "Not Found") << endl;

    return 0;
}
