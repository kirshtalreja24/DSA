/*
    Odd Even Linked List (LeetCode 328)

    Given the head of a singly linked list, group all the nodes with odd
    indices together followed by the nodes with even indices, and return the
    reordered list.

    The first node is considered odd, the second node is even, and so on
    (positions, not values). The relative order inside both the odd and the
    even groups should remain as it was in the input.

    You must solve the problem in O(1) extra space and O(n) time.

    Constraints:
      - The number of nodes in the list is in the range [0, 10^4].
      - -10^6 <= Node.val <= 10^6

    Input:  head = [1, 2, 3, 4, 5]
    Output: [1, 3, 5, 2, 4]

    Input:  head = [2, 1, 3, 5, 6, 4, 7]
    Output: [2, 3, 6, 7, 1, 5, 4]
    Explanation: positions 1, 3, 5, 7 hold 2, 3, 6, 7; positions 2, 4, 6 hold 1, 5, 4

    Input:  head = []
    Output: []

    Input:  head = [1]
    Output: [1]

    Input:  head = [1, 2]
    Output: [1, 2]

    Input:  head = [1, 2, 3, 4]
    Output: [1, 3, 2, 4]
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

    ListNode* c = oddEvenList(build({}));
    print(c);

    ListNode* d = oddEvenList(build({1}));
    print(d);

    ListNode* e = oddEvenList(build({1, 2}));
    print(e);

    ListNode* f = oddEvenList(build({1, 2, 3, 4}));
    print(f);

    freeList(a);
    freeList(b);
    freeList(c);
    freeList(d);
    freeList(e);
    freeList(f);
    return 0;
}
