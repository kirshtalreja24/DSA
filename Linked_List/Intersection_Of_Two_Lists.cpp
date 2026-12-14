/*
    Intersection of Two Linked Lists (LeetCode 160)

    Return the node where two singly linked lists intersect, or null if they
    do not intersect.

    Input:  listA = [4, 1, 8, 4, 5], listB = [5, 6, 1, 8, 4, 5]
            (the lists share the nodes [8, 4, 5])
    Output: 8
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

// Each pointer walks its own list then switches to the other; both travel lenA + lenB
// steps, so they line up at the intersection (or both reach null together)
ListNode* getIntersectionNode(ListNode* headA, ListNode* headB) {
    ListNode* a = headA;
    ListNode* b = headB;
    while (a != b) {
        a = a ? a->next : headB;
        b = b ? b->next : headA;
    }
    return a;
}

int main() {
    ListNode* common = build({8, 4, 5});
    ListNode* headA = build({4, 1});
    headA->next->next = common;
    ListNode* headB = build({5, 6, 1});
    headB->next->next->next = common;

    ListNode* meet = getIntersectionNode(headA, headB);
    if (meet) cout << meet->val << endl;
    else cout << "No intersection" << endl;

    // Detach the shared part before freeing so it is deleted only once
    headA->next->next = nullptr;
    headB->next->next->next = nullptr;
    freeList(headA);
    freeList(headB);
    freeList(common);
    return 0;
}
