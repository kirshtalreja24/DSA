/*
    Copy List with Random Pointer (LeetCode 138)

    Each node has a next pointer and a random pointer that can point to any node
    in the list or be null. Return a deep copy of the list.

    Input:  [[7, null], [13, 0], [11, 4], [10, 2], [1, 0]]
            (each pair is [value, index of the node that random points to])
    Output: [[7, null], [13, 0], [11, 4], [10, 2], [1, 0]]
*/

#include <iostream>
#include <vector>
using namespace std;

struct Node {
    int val;
    Node* next;
    Node* random;
    Node(int x) : val(x), next(nullptr), random(nullptr) {}
};

// Step 1: insert each copy right after its original: A -> A' -> B -> B' ...
// Step 2: the copy's random is the node right after the original's random
// Step 3: separate the two lists. O(n) time, O(1) extra space
Node* copyRandomList(Node* head) {
    for (Node* curr = head; curr; curr = curr->next->next) {
        Node* copy = new Node(curr->val);
        copy->next = curr->next;
        curr->next = copy;
    }

    for (Node* curr = head; curr; curr = curr->next->next) {
        if (curr->random) curr->next->random = curr->random->next;
    }

    Node dummy(0);
    Node* copyTail = &dummy;
    for (Node* curr = head; curr; curr = curr->next) {
        copyTail->next = curr->next;
        copyTail = copyTail->next;
        curr->next = curr->next->next;
    }
    return dummy.next;
}

// Prints each node as [value, index of random node]
void print(Node* head) {
    vector<Node*> nodes;
    for (Node* curr = head; curr; curr = curr->next) nodes.push_back(curr);

    for (Node* node : nodes) {
        cout << "[" << node->val << ", ";
        if (!node->random) {
            cout << "null";
        } else {
            for (int i = 0; i < (int)nodes.size(); i++) {
                if (nodes[i] == node->random) cout << i;
            }
        }
        cout << "] ";
    }
    cout << endl;
}

void freeList(Node* head) {
    while (head) {
        Node* next = head->next;
        delete head;
        head = next;
    }
}

int main() {
    vector<int> values = {7, 13, 11, 10, 1};
    vector<int> randomIndex = {-1, 0, 4, 2, 0};

    vector<Node*> nodes;
    for (int v : values) nodes.push_back(new Node(v));
    for (int i = 0; i < (int)nodes.size(); i++) {
        if (i + 1 < (int)nodes.size()) nodes[i]->next = nodes[i + 1];
        if (randomIndex[i] != -1) nodes[i]->random = nodes[randomIndex[i]];
    }

    Node* copy = copyRandomList(nodes[0]);
    print(copy);

    freeList(nodes[0]);
    freeList(copy);
    return 0;
}
