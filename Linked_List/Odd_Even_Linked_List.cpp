/*
    Odd Even Linked List (LeetCode 328)

    Group all nodes at odd positions first, followed by the nodes at even
    positions (positions are 1-based, not values). Keep the relative order inside
    each group. Use O(1) extra space.

    Input:  head = [1, 2, 3, 4, 5]
    Output: [1, 3, 5, 2, 4]

    Input:  head = [2, 1, 3, 5, 6, 4, 7]
    Output: [2, 3, 6, 7, 1, 5, 4]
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

// Builds the odd chain and the even chain in one pass, then attaches the even chain after the odd one
ListNode* oddEvenList(ListNode* head) {
    if (!head) return head;

    ListNode* odd = head;
    ListNode* even = head->next;
    ListNode* evenHead = even;

    while (even && even->next) {
        odd->next = even->next;
        odd = odd->next;
        even->next = odd->next;
        even = even->next;
    }
    odd->next = evenHead;
    return head;
}

int main() {
    ListNode* a = oddEvenList(build({1, 2, 3, 4, 5}));
    print(a);

    ListNode* b = oddEvenList(build({2, 1, 3, 5, 6, 4, 7}));
    print(b);

    freeList(a);
    freeList(b);
    return 0;
}
