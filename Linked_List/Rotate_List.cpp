/*
    Rotate List (LeetCode 61)

    Given the head of a linked list, rotate the list to the right by k places.
    Rotating by one place moves the last node to the front of the list.

    Constraints:
      - The number of nodes in the list is in the range [0, 500].
      - -100 <= Node.val <= 100
      - 0 <= k <= 2 * 10^9

    Input:  head = [1, 2, 3, 4, 5], k = 2
    Output: [4, 5, 1, 2, 3]
    Explanation: rotate 1 step: [5, 1, 2, 3, 4], rotate 2 steps: [4, 5, 1, 2, 3]

    Input:  head = [0, 1, 2], k = 4
    Output: [2, 0, 1]
    Explanation: rotating by 3 (the length) gives the same list, so k = 4 acts like k = 1

    Input:  head = [], k = 1
    Output: []

    Input:  head = [1], k = 99
    Output: [1]

    Input:  head = [1, 2], k = 2
    Output: [1, 2]
    Explanation: k is a multiple of the length, so the list does not change

    Input:  head = [1, 2, 3], k = 0
    Output: [1, 2, 3]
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
    cout << "[";
    for (; head; head = head->next) cout << head->val << (head->next ? ", " : "");
    cout << "]" << endl;
}

void freeList(ListNode* head) {
    while (head) {
        ListNode* next = head->next;
        delete head;
        head = next;
    }
}

// Connect the tail to the head to form a ring, then break it (n - k % n) nodes from the start
ListNode* rotateRight(ListNode* head, int k) {
    if (!head || !head->next) return head;

    int n = 1;
    ListNode* tail = head;
    while (tail->next) {
        tail = tail->next;
        n++;
    }

    k %= n;
    if (k == 0) return head;

    tail->next = head;
    ListNode* newTail = head;
    for (int i = 1; i < n - k; i++) newTail = newTail->next;

    ListNode* newHead = newTail->next;
    newTail->next = nullptr;
    return newHead;
}

int main() {
    ListNode* a = rotateRight(build({1, 2, 3, 4, 5}), 2);
    print(a);

    ListNode* b = rotateRight(build({0, 1, 2}), 4);
    print(b);

    ListNode* c = rotateRight(build({}), 1);
    print(c);

    ListNode* d = rotateRight(build({1}), 99);
    print(d);

    ListNode* e = rotateRight(build({1, 2}), 2);
    print(e);

    ListNode* f = rotateRight(build({1, 2, 3}), 0);
    print(f);

    freeList(a);
    freeList(b);
    freeList(c);
    freeList(d);
    freeList(e);
    freeList(f);
    return 0;
}
