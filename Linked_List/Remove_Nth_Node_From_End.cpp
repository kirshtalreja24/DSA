/*
    Remove Nth Node From End of List (LeetCode 19)

    Remove the nth node from the end of the list in one pass and return the head.

    Input:  head = [1, 2, 3, 4, 5], n = 2
    Output: [1, 2, 3, 5]

    Input:  head = [1], n = 1
    Output: []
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
    cout << "[ ";
    for (; head; head = head->next) cout << head->val << " ";
    cout << "]" << endl;
}

void freeList(ListNode* head) {
    while (head) {
        ListNode* next = head->next;
        delete head;
        head = next;
    }
}

// Move fast n steps ahead; when fast reaches the last node, slow is just before the target
ListNode* removeNthFromEnd(ListNode* head, int n) {
    ListNode dummy(0);
    dummy.next = head;
    ListNode* slow = &dummy;
    ListNode* fast = &dummy;

    for (int i = 0; i < n; i++) fast = fast->next;
    while (fast->next) {
        slow = slow->next;
        fast = fast->next;
    }

    ListNode* target = slow->next;
    slow->next = target->next;
    delete target;
    return dummy.next;
}

int main() {
    ListNode* a = removeNthFromEnd(build({1, 2, 3, 4, 5}), 2);
    print(a);

    ListNode* b = removeNthFromEnd(build({1}), 1);
    print(b);

    freeList(a);
    freeList(b);
    return 0;
}
