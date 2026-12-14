/*
    LRU Cache (LeetCode 146)

    Design a data structure that follows the rules of a Least Recently Used
    (LRU) cache. Implement the LRUCache class:
      LRUCache(int capacity)  initializes the cache with a positive capacity.
      int get(int key)        returns the value of the key if the key exists,
                              otherwise returns -1.
      void put(int key, int value)
                              updates the value of the key if the key exists.
                              Otherwise, adds the key-value pair to the cache.
                              If the number of keys exceeds the capacity because
                              of this operation, evicts the least recently used
                              key.

    Both get and put count as a "use" of the key. The functions get and put
    must each run in O(1) average time complexity.

    Constraints:
      - 1 <= capacity <= 3000
      - 0 <= key <= 10^4
      - 0 <= value <= 10^5
      - At most 2 * 10^5 calls will be made to get and put.

    Input:  capacity = 2
            put(1, 1), put(2, 2), get(1), put(3, 3), get(2),
            put(4, 4), get(1), get(3), get(4)
    Output: 1 -1 -1 3 4
    Explanation: put(3, 3) evicts key 2, put(4, 4) evicts key 1

    Input:  capacity = 1
            put(2, 1), get(2), put(3, 2), get(2), get(3)
    Output: 1 -1 2

    Input:  capacity = 2
            put(2, 1), put(2, 2), get(2), put(1, 1), put(4, 1), get(2)
    Output: 2 -1
    Explanation: updating key 2 does not add a new key; key 1 is used after
                 key 2, so put(4, 1) evicts key 2

    Input:  capacity = 2
            put(2, 1), put(1, 1), get(2), put(4, 1), get(1), get(2)
    Output: 1 -1 1
    Explanation: get(2) makes key 2 recently used, so put(4, 1) evicts key 1

    Input:  capacity = 1
            get(1), put(1, 5), get(1)
    Output: -1 5
    Explanation: get on an empty cache returns -1
*/

#include <iostream>
#include <unordered_map>
using namespace std;

// Doubly linked list ordered from most recent (after head) to least recent (before tail),
// plus a hash map from key to node for O(1) lookup
class LRUCache {
    struct Node {
        int key, value;
        Node* prev;
        Node* next;
        Node(int k, int v) : key(k), value(v), prev(nullptr), next(nullptr) {}
    };

    int capacity;
    unordered_map<int, Node*> nodes;
    Node* head;
    Node* tail;

    void remove(Node* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }

    void addToFront(Node* node) {
        node->next = head->next;
        node->prev = head;
        head->next->prev = node;
        head->next = node;
    }

public:
    LRUCache(int capacity) : capacity(capacity) {
        head = new Node(0, 0);
        tail = new Node(0, 0);
        head->next = tail;
        tail->prev = head;
    }

    ~LRUCache() {
        Node* curr = head;
        while (curr) {
            Node* next = curr->next;
            delete curr;
            curr = next;
        }
    }

    int get(int key) {
        if (!nodes.count(key)) return -1;

        Node* node = nodes[key];
        remove(node);
        addToFront(node);
        return node->value;
    }

    void put(int key, int value) {
        if (nodes.count(key)) {
            Node* node = nodes[key];
            node->value = value;
            remove(node);
            addToFront(node);
            return;
        }

        if ((int)nodes.size() == capacity) {
            Node* lru = tail->prev;
            remove(lru);
            nodes.erase(lru->key);
            delete lru;
        }

        Node* node = new Node(key, value);
        addToFront(node);
        nodes[key] = node;
    }
};

int main() {
    LRUCache a(2);
    a.put(1, 1);
    a.put(2, 2);
    cout << a.get(1) << " ";
    a.put(3, 3);
    cout << a.get(2) << " ";
    a.put(4, 4);
    cout << a.get(1) << " ";
    cout << a.get(3) << " ";
    cout << a.get(4) << endl;

    LRUCache b(1);
    b.put(2, 1);
    cout << b.get(2) << " ";
    b.put(3, 2);
    cout << b.get(2) << " ";
    cout << b.get(3) << endl;

    LRUCache c(2);
    c.put(2, 1);
    c.put(2, 2);
    cout << c.get(2) << " ";
    c.put(1, 1);
    c.put(4, 1);
    cout << c.get(2) << endl;

    LRUCache d(2);
    d.put(2, 1);
    d.put(1, 1);
    cout << d.get(2) << " ";
    d.put(4, 1);
    cout << d.get(1) << " ";
    cout << d.get(2) << endl;

    LRUCache e(1);
    cout << e.get(1) << " ";
    e.put(1, 5);
    cout << e.get(1) << endl;
    return 0;
}
