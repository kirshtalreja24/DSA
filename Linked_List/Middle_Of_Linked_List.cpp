/*
    Middle of the Linked List (LeetCode 876)

    Return the middle node of the list. If there are two middle nodes, return the
    second one.

    Input:  head = [1, 2, 3, 4, 5]
    Output: 3

    Input:  head = [1, 2, 3, 4, 5, 6]
    Output: 4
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

void freeList(ListNode* head) {
    while (head) {
        ListNode* next = head->next;
        delete head;
        head = next;
    }
}

// Slow moves one step, fast moves two; when fast reaches the end, slow is in the middle
ListNode* middleNode(ListNode* head) {
    ListNode* slow = head;
    ListNode* fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}

int main() {
    ListNode* a = build({1, 2, 3, 4, 5});
    ListNode* b = build({1, 2, 3, 4, 5, 6});

    cout << middleNode(a)->val << endl;
    cout << middleNode(b)->val << endl;

    freeList(a);
    freeList(b);
    return 0;
}
