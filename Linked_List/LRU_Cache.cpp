/*
    LRU Cache (LeetCode 146)

    Design a cache with a fixed capacity:
      get(key)        returns the value of key, or -1 if it is not present
      put(key, value) inserts or updates key; if the cache is full, it first
                      removes the least recently used key
    Both operations must run in O(1).

    Input:  capacity = 2
            put(1, 1), put(2, 2), get(1), put(3, 3), get(2),
            put(4, 4), get(1), get(3), get(4)
    Output: 1 -1 -1 3 4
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
    LRUCache cache(2);
    cache.put(1, 1);
    cache.put(2, 2);
    cout << cache.get(1) << " ";
    cache.put(3, 3);
    cout << cache.get(2) << " ";
    cache.put(4, 4);
    cout << cache.get(1) << " ";
    cout << cache.get(3) << " ";
    cout << cache.get(4) << endl;
    return 0;
}
