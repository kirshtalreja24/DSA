/*
    Middle of the Linked List (LeetCode 876)

    Given the head of a singly linked list, return the middle node of the
    linked list. If there are two middle nodes, return the second middle node.

    The program prints the value of the returned middle node.

    Constraints:
      - The number of nodes in the list is in the range [1, 100].
      - 1 <= Node.val <= 100

    Input:  head = [1, 2, 3, 4, 5]
    Output: 3

    Input:  head = [1, 2, 3, 4, 5, 6]
    Output: 4
    Explanation: the two middle nodes are 3 and 4; the second one is returned

    Input:  head = [1]
    Output: 1

    Input:  head = [1, 2]
    Output: 2

    Input:  head = [10, 20, 30]
    Output: 20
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
    ListNode* c = build({1});
    ListNode* d = build({1, 2});
    ListNode* e = build({10, 20, 30});

    cout << middleNode(a)->val << endl;
    cout << middleNode(b)->val << endl;
    cout << middleNode(c)->val << endl;
    cout << middleNode(d)->val << endl;
    cout << middleNode(e)->val << endl;

    freeList(a);
    freeList(b);
    freeList(c);
    freeList(d);
    freeList(e);
    return 0;
}
