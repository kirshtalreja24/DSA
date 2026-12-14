/*
    Rotate List (LeetCode 61)

    Rotate the list to the right by k places.

    Input:  head = [1, 2, 3, 4, 5], k = 2
    Output: [4, 5, 1, 2, 3]

    Input:  head = [0, 1, 2], k = 4
    Output: [2, 0, 1]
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

// Connect the tail to the head to form a ring, then break it (n - k % n) nodes from the start
ListNode* rotateRight(ListNode* head, int k) {
    if (!head || !head->next) return head;

    int n = 1;
    ListNode* tail = head;
    while (tail->next) {
        tail = tail->next;
        n++;
    }

    k %= n;
    if (k == 0) return head;

    tail->next = head;
    ListNode* newTail = head;
    for (int i = 1; i < n - k; i++) newTail = newTail->next;

    ListNode* newHead = newTail->next;
    newTail->next = nullptr;
    return newHead;
}

int main() {
    ListNode* a = rotateRight(build({1, 2, 3, 4, 5}), 2);
    print(a);

    ListNode* b = rotateRight(build({0, 1, 2}), 4);
    print(b);

    freeList(a);
    freeList(b);
    return 0;
}
