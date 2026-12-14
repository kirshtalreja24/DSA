/*
    Copy List with Random Pointer (LeetCode 138)

    A linked list of length n is given such that each node contains an extra
    random pointer, which could point to any node in the list, or null.

    Construct a deep copy of the list. The deep copy should consist of exactly n
    brand new nodes, where each new node has its value set to the value of its
    corresponding original node. Both the next and random pointers of the new
    nodes should point to new nodes in the copied list, so that the pointers in
    the original list and the copied list represent the same list state. None of
    the pointers in the new list should point to nodes in the original list.

    For example, if there are two nodes X and Y in the original list where
    X.random --> Y, then for the corresponding two nodes x and y in the copied
    list, x.random --> y.

    Return the head of the copied linked list.

    The list is shown in the input/output as a list of n nodes, where each node
    is a pair [val, random_index]:
      - val: the value of the node
      - random_index: the index (0 to n - 1) of the node the random pointer
        points to, or null if it does not point to any node
    Your code is only given the head of the original list.

    Constraints:
      - 0 <= n <= 1000
      - -10^4 <= Node.val <= 10^4
      - Node.random is null or points to some node in the linked list.

    Input:  [[7, null], [13, 0], [11, 4], [10, 2], [1, 0]]
    Output: [[7, null], [13, 0], [11, 4], [10, 2], [1, 0]]

    Input:  [[1, 1], [2, 1]]
    Output: [[1, 1], [2, 1]]

    Input:  [[3, null], [3, 0], [3, null]]
    Output: [[3, null], [3, 0], [3, null]]

    Input:  [[5, 0]]
    Output: [[5, 0]]
    Explanation: the single node's random pointer points to itself

    Input:  []
    Output: []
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

// Builds the list from values and random indexes (-1 means null)
Node* build(const vector<int>& values, const vector<int>& randomIndex) {
    vector<Node*> nodes;
    for (int v : values) nodes.push_back(new Node(v));
    for (int i = 0; i < (int)nodes.size(); i++) {
        if (i + 1 < (int)nodes.size()) nodes[i]->next = nodes[i + 1];
        if (randomIndex[i] != -1) nodes[i]->random = nodes[randomIndex[i]];
    }
    return nodes.empty() ? nullptr : nodes[0];
}

// Prints the list as [[value, index of random node], ...]
void print(Node* head) {
    vector<Node*> nodes;
    for (Node* curr = head; curr; curr = curr->next) nodes.push_back(curr);

    cout << "[";
    for (int i = 0; i < (int)nodes.size(); i++) {
        cout << "[" << nodes[i]->val << ", ";
        if (!nodes[i]->random) {
            cout << "null";
        } else {
            for (int j = 0; j < (int)nodes.size(); j++) {
                if (nodes[j] == nodes[i]->random) cout << j;
            }
        }
        cout << "]" << (i + 1 < (int)nodes.size() ? ", " : "");
    }
    cout << "]" << endl;
}

void freeList(Node* head) {
    while (head) {
        Node* next = head->next;
        delete head;
        head = next;
    }
}

// Builds the list, prints its deep copy and frees both lists
void run(const vector<int>& values, const vector<int>& randomIndex) {
    Node* head = build(values, randomIndex);
    Node* copy = copyRandomList(head);
    print(copy);

    freeList(head);
    freeList(copy);
}

int main() {
    run({7, 13, 11, 10, 1}, {-1, 0, 4, 2, 0});
    run({1, 2}, {1, 1});
    run({3, 3, 3}, {-1, 0, -1});
    run({5}, {0});
    run({}, {});
    return 0;
}
