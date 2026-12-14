/*
    Merge k Sorted Lists (LeetCode 23)

    Merge k sorted linked lists into one sorted linked list.

    Input:  lists = [[1, 4, 5], [1, 3, 4], [2, 6]]
    Output: [1, 1, 2, 3, 4, 4, 5, 6]
*/

#include <iostream>
#include <vector>
#include <queue>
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

struct CompareNodes {
    bool operator()(ListNode* a, ListNode* b) const {
        return a->val > b->val;
    }
};

// The min-heap holds the current front of every list; take the smallest and push its next node.
// O(N log k) for N nodes in total
ListNode* mergeKLists(const vector<ListNode*>& lists) {
    priority_queue<ListNode*, vector<ListNode*>, CompareNodes> minHeap;
    for (ListNode* head : lists) {
        if (head) minHeap.push(head);
    }

    ListNode dummy(0);
    ListNode* tail = &dummy;
    while (!minHeap.empty()) {
        ListNode* node = minHeap.top();
        minHeap.pop();
        tail->next = node;
        tail = node;
        if (node->next) minHeap.push(node->next);
    }
    return dummy.next;
}

int main() {
    ListNode* merged = mergeKLists({build({1, 4, 5}), build({1, 3, 4}), build({2, 6})});
    print(merged);
    freeList(merged);
    return 0;
}
