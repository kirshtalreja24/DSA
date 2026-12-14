/*
    Reverse Nodes in k-Group (LeetCode 25)

    Given the head of a linked list, reverse the nodes of the list k at a time,
    and return the modified list.

    k is a positive integer and is less than or equal to the length of the
    linked list. If the number of nodes is not a multiple of k, then the
    left-out nodes at the end should remain as they are.

    You may not alter the values in the list's nodes; only the nodes themselves
    may be changed.

    Follow up: can you solve the problem in O(1) extra memory?

    Constraints:
      - The number of nodes in the list is n.
      - 1 <= k <= n <= 5000
      - 0 <= Node.val <= 1000

    Input:  head = [1, 2, 3, 4, 5], k = 2
    Output: [2, 1, 4, 3, 5]

    Input:  head = [1, 2, 3, 4, 5], k = 3
    Output: [3, 2, 1, 4, 5]
    Explanation: only one full group of 3; the last two nodes stay in place

    Input:  head = [1, 2, 3], k = 1
    Output: [1, 2, 3]
    Explanation: groups of size 1 do not change the list

    Input:  head = [1, 2, 3, 4], k = 4
    Output: [4, 3, 2, 1]
    Explanation: k equals the length, so the whole list is reversed

    Input:  head = [1], k = 1
    Output: [1]

    Input:  head = [1, 2, 3, 4, 5, 6], k = 3
    Output: [3, 2, 1, 6, 5, 4]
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

// For each full group of k: reverse it in place and reconnect it between the previous and next groups
ListNode* reverseKGroup(ListNode* head, int k) {
    ListNode dummy(0);
    dummy.next = head;
    ListNode* groupPrev = &dummy;

    while (true) {
        ListNode* kth = groupPrev;
        for (int i = 0; i < k && kth; i++) kth = kth->next;
        if (!kth) break;

        ListNode* groupNext = kth->next;
        ListNode* prev = groupNext;
        ListNode* curr = groupPrev->next;
        while (curr != groupNext) {
            ListNode* next = curr->next;
            curr->next = prev;
            prev = curr;
            curr = next;
        }

        ListNode* oldFirst = groupPrev->next;
        groupPrev->next = kth;
        groupPrev = oldFirst;
    }
    return dummy.next;
}

int main() {
    ListNode* a = reverseKGroup(build({1, 2, 3, 4, 5}), 2);
    print(a);

    ListNode* b = reverseKGroup(build({1, 2, 3, 4, 5}), 3);
    print(b);

    ListNode* c = reverseKGroup(build({1, 2, 3}), 1);
    print(c);

    ListNode* d = reverseKGroup(build({1, 2, 3, 4}), 4);
    print(d);

    ListNode* e = reverseKGroup(build({1}), 1);
    print(e);

    ListNode* f = reverseKGroup(build({1, 2, 3, 4, 5, 6}), 3);
    print(f);

    freeList(a);
    freeList(b);
    freeList(c);
    freeList(d);
    freeList(e);
    freeList(f);
    return 0;
}
