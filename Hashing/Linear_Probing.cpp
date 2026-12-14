#include <iostream>
using namespace std;

// Open addressing hash table using linear probing
class HashMap {
    static const int TABLE_SIZE = 10;
    static const int EMPTY = -1;
    static const int DELETED = -2;
    int table[TABLE_SIZE];

    int hash(int value) {
        return value % TABLE_SIZE;
    }

public:
    HashMap() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            table[i] = EMPTY;
        }
    }

    // Probes hash, hash+1, hash+2, ... (quadratic probing would use hash + i*i)
    void insert(int value) {
        int hashIndex = hash(value);

        for (int i = 0; i < TABLE_SIZE; i++) {
            int probeIndex = (hashIndex + i) % TABLE_SIZE;
            if (table[probeIndex] == EMPTY || table[probeIndex] == DELETED) {
                table[probeIndex] = value;
                cout << "Value " << value << " inserted at index " << probeIndex << endl;
                return;
            }
        }

        cout << "Hash table is full, cannot insert " << value << endl;
    }

    // Marks the slot as DELETED so later probes do not stop early
    void remove(int value) {
        int hashIndex = hash(value);

        for (int i = 0; i < TABLE_SIZE; i++) {
            int probeIndex = (hashIndex + i) % TABLE_SIZE;

            if (table[probeIndex] == value) {
                table[probeIndex] = DELETED;
                cout << "Value " << value << " deleted from index " << probeIndex << endl;
                return;
            }
            if (table[probeIndex] == EMPTY) break;
        }

        cout << "Value " << value << " not found" << endl;
    }

    void display() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << "Index " << i << ": ";
            if (table[i] == EMPTY) {
                cout << "Empty" << endl;
            } else if (table[i] == DELETED) {
                cout << "Deleted" << endl;
            } else {
                cout << table[i] << endl;
            }
        }
    }
};

int main() {
    HashMap map;

    for (int x : {70, 50, 85, 92, 73, 101, 76}) {
        map.insert(x);
    }

    cout << "\nHash table:" << endl;
    map.display();

    cout << endl;
    map.remove(85);
    map.remove(73);
    map.remove(100);

    cout << "\nUpdated hash table:" << endl;
    map.display();

    return 0;
}
