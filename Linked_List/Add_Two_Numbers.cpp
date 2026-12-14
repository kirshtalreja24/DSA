/*
    Add Two Numbers (LeetCode 2)

    Two non-negative numbers are stored as linked lists with their digits in
    reverse order. Add them and return the sum as a linked list in the same form.

    Input:  l1 = [2, 4, 3], l2 = [5, 6, 4]
    Output: [7, 0, 8]
    (342 + 465 = 807)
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

// Adds digit by digit like on paper, carrying into the next node: O(max(m, n))
ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
    ListNode dummy(0);
    ListNode* tail = &dummy;
    int carry = 0;

    while (l1 || l2 || carry) {
        int sum = carry;
        if (l1) {
            sum += l1->val;
            l1 = l1->next;
        }
        if (l2) {
            sum += l2->val;
            l2 = l2->next;
        }
        carry = sum / 10;
        tail->next = new ListNode(sum % 10);
        tail = tail->next;
    }
    return dummy.next;
}

int main() {
    ListNode* l1 = build({2, 4, 3});
    ListNode* l2 = build({5, 6, 4});

    ListNode* sum = addTwoNumbers(l1, l2);
    print(sum);

    freeList(l1);
    freeList(l2);
    freeList(sum);
    return 0;
}
