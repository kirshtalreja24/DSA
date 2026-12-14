/*
    Add Two Numbers (LeetCode 2)

    You are given two non-empty linked lists representing two non-negative
    integers. The digits are stored in reverse order, and each of their nodes
    contains a single digit. Add the two numbers and return the sum as a linked
    list, also with its digits in reverse order.

    You may assume the two numbers do not contain any leading zero, except the
    number 0 itself.

    Constraints:
      - The number of nodes in each linked list is in the range [1, 100].
      - 0 <= Node.val <= 9
      - It is guaranteed that each list represents a number that does not have
        leading zeros.

    Input:  l1 = [2, 4, 3], l2 = [5, 6, 4]
    Output: [7, 0, 8]
    Explanation: 342 + 465 = 807

    Input:  l1 = [0], l2 = [0]
    Output: [0]

    Input:  l1 = [9, 9, 9, 9, 9, 9, 9], l2 = [9, 9, 9, 9]
    Output: [8, 9, 9, 9, 0, 0, 0, 1]
    Explanation: 9999999 + 9999 = 10009998

    Input:  l1 = [5], l2 = [5]
    Output: [0, 1]
    Explanation: 5 + 5 = 10, the carry at the end creates a new node

    Input:  l1 = [1, 8], l2 = [0]
    Output: [1, 8]
    Explanation: 81 + 0 = 81, the lists have different lengths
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

// Builds both lists, prints their sum and frees all three lists
void run(const vector<int>& a, const vector<int>& b) {
    ListNode* l1 = build(a);
    ListNode* l2 = build(b);

    ListNode* sum = addTwoNumbers(l1, l2);
    print(sum);

    freeList(l1);
    freeList(l2);
    freeList(sum);
}

int main() {
    run({2, 4, 3}, {5, 6, 4});
    run({0}, {0});
    run({9, 9, 9, 9, 9, 9, 9}, {9, 9, 9, 9});
    run({5}, {5});
    run({1, 8}, {0});
    return 0;
}
