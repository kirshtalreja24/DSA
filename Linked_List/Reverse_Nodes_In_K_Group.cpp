/*
    Reverse Nodes in k-Group (LeetCode 25)

    Reverse the nodes of the list k at a time. If the number of remaining nodes
    is less than k, leave them as they are.

    Input:  head = [1, 2, 3, 4, 5], k = 2
    Output: [2, 1, 4, 3, 5]

    Input:  head = [1, 2, 3, 4, 5], k = 3
    Output: [3, 2, 1, 4, 5]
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

    freeList(a);
    freeList(b);
    return 0;
}
