#include <iostream>
#include <vector>
using namespace std;

const int INITIAL_SIZE = 20;
const double LOAD_FACTOR_THRESHOLD = 0.7;

struct DataItem {
    int key;
    int data;
};

// Linear probing hash table that doubles its size when the load factor gets too high
class HashTable {
    vector<DataItem*> table;
    DataItem* deletedMarker;
    int currentSize;
    int tableSize;

    int hashCode(int key) {
        return key % tableSize;
    }

    double loadFactor() {
        return (double)currentSize / tableSize;
    }

    // Doubles the table and reinserts every live item
    void resizeTable() {
        vector<DataItem*> oldTable = table;

        tableSize *= 2;
        table.assign(tableSize, nullptr);
        currentSize = 0;

        for (DataItem* item : oldTable) {
            if (item != nullptr && item != deletedMarker) {
                insert(item->key, item->data);
                delete item;
            }
        }
    }

public:
    HashTable() {
        tableSize = INITIAL_SIZE;
        currentSize = 0;
        table.assign(tableSize, nullptr);
        deletedMarker = new DataItem{-1, -1};
    }

    ~HashTable() {
        for (DataItem* item : table) {
            if (item != nullptr && item != deletedMarker) {
                delete item;
            }
        }
        delete deletedMarker;
    }

    DataItem* search(int key) {
        int index = hashCode(key);
        while (table[index] != nullptr) {
            if (table[index] != deletedMarker && table[index]->key == key) {
                return table[index];
            }
            index = (index + 1) % tableSize;
        }
        return nullptr;
    }

    // Inserts a key, or updates its data if the key already exists
    void insert(int key, int data) {
        if (loadFactor() > LOAD_FACTOR_THRESHOLD) {
            resizeTable();
        }

        DataItem* existing = search(key);
        if (existing != nullptr) {
            existing->data = data;
            return;
        }

        int index = hashCode(key);
        while (table[index] != nullptr && table[index] != deletedMarker) {
            index = (index + 1) % tableSize;
        }
        table[index] = new DataItem{key, data};
        currentSize++;
    }

    // Removes a key, leaving a marker so later probes continue past this slot
    void remove(int key) {
        int index = hashCode(key);
        while (table[index] != nullptr) {
            if (table[index] != deletedMarker && table[index]->key == key) {
                delete table[index];
                table[index] = deletedMarker;
                currentSize--;
                return;
            }
            index = (index + 1) % tableSize;
        }
    }

    void display() {
        for (DataItem* item : table) {
            if (item != nullptr && item != deletedMarker) {
                cout << " (" << item->key << "," << item->data << ")";
            } else {
                cout << " ~~ ";
            }
        }
        cout << endl;
    }
};

int main() {
    HashTable hashTable;

    hashTable.insert(1, 20);
    hashTable.insert(2, 70);
    hashTable.insert(42, 80);
    hashTable.insert(4, 25);
    hashTable.insert(12, 44);
    hashTable.insert(14, 32);
    hashTable.insert(17, 11);
    hashTable.insert(13, 78);
    hashTable.insert(37, 97);

    cout << "Hash table:";
    hashTable.display();

    int key = 37;
    DataItem* item = hashTable.search(key);
    if (item != nullptr) {
        cout << "Found: (" << item->key << ", " << item->data << ")" << endl;
    } else {
        cout << "Key " << key << " not found" << endl;
    }

    hashTable.remove(key);
    cout << "After deleting " << key << ":";
    hashTable.display();

    return 0;
}
