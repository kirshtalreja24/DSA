/*
    Reverse Linked List (LeetCode 206)

    Reverse a singly linked list and return the new head.

    Input:  head = [1, 2, 3, 4, 5]
    Output: [5, 4, 3, 2, 1]
*/

#include <iostream>
#include <vector>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

ListNode* build(const vector<int>& values) {
    ListNode dummy(0);
    ListNode* tail = &dummy;
    for (int v : values) {
        tail->next = new ListNode(v);
        tail = tail->next;
    }
    return dummy.next;
}

void print(ListNode* head) {
    for (; head; head = head->next) cout << head->val << " ";
    cout << endl;
}

void freeList(ListNode* head) {
    while (head) {
        ListNode* next = head->next;
        delete head;
        head = next;
    }
}

// Iterative: point each node back to its previous node: O(n), O(1) space
ListNode* reverseIterative(ListNode* head) {
    ListNode* prev = nullptr;
    while (head) {
        ListNode* next = head->next;
        head->next = prev;
        prev = head;
        head = next;
    }
    return prev;
}

// Recursive: reverse the rest, then hang the current node after its old next node
ListNode* reverseRecursive(ListNode* head) {
    if (!head || !head->next) return head;

    ListNode* newHead = reverseRecursive(head->next);
    head->next->next = head;
    head->next = nullptr;
    return newHead;
}

int main() {
    ListNode* a = reverseIterative(build({1, 2, 3, 4, 5}));
    print(a);

    ListNode* b = reverseRecursive(build({1, 2, 3, 4, 5}));
    print(b);

    freeList(a);
    freeList(b);
    return 0;
}
