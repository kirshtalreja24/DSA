/*
    Merge Two Sorted Lists (LeetCode 21)

    You are given the heads of two sorted linked lists list1 and list2.

    Merge the two lists into one sorted list. The list should be made by
    splicing together the nodes of the first two lists (reuse the existing
    nodes, do not create new ones). Return the head of the merged linked list.

    Constraints:
      - The number of nodes in both lists is in the range [0, 50].
      - -100 <= Node.val <= 100
      - Both list1 and list2 are sorted in non-decreasing order.

    Input:  list1 = [1, 2, 4], list2 = [1, 3, 4]
    Output: [1, 1, 2, 3, 4, 4]

    Input:  list1 = [], list2 = []
    Output: []

    Input:  list1 = [], list2 = [0]
    Output: [0]

    Input:  list1 = [5], list2 = [1, 2, 4]
    Output: [1, 2, 4, 5]
    Explanation: list2 runs out first, so the rest of list1 is attached

    Input:  list1 = [-3, 0, 7], list2 = [-1, 0, 9, 10]
    Output: [-3, -1, 0, 0, 7, 9, 10]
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

// A dummy node avoids special-casing the head; always take the smaller front node: O(n + m)
ListNode* mergeTwoLists(ListNode* a, ListNode* b) {
    ListNode dummy(0);
    ListNode* tail = &dummy;

    while (a && b) {
        if (a->val <= b->val) {
            tail->next = a;
            a = a->next;
        } else {
            tail->next = b;
            b = b->next;
        }
        tail = tail->next;
    }
    tail->next = a ? a : b;
    return dummy.next;
}

int main() {
    ListNode* a = mergeTwoLists(build({1, 2, 4}), build({1, 3, 4}));
    print(a);

    ListNode* b = mergeTwoLists(build({}), build({}));
    print(b);

    ListNode* c = mergeTwoLists(build({}), build({0}));
    print(c);

    ListNode* d = mergeTwoLists(build({5}), build({1, 2, 4}));
    print(d);

    ListNode* e = mergeTwoLists(build({-3, 0, 7}), build({-1, 0, 9, 10}));
    print(e);

    freeList(a);
    freeList(b);
    freeList(c);
    freeList(d);
    freeList(e);
    return 0;
}
