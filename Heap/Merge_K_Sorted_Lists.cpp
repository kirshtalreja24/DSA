/*
    Merge k Sorted Lists (LeetCode 23)

    You are given an array of k linked lists lists, where each linked list is
    sorted in ascending order. Merge all the linked lists into one sorted linked
    list and return it.

    Constraints:
    - k == lists.length
    - 0 <= k <= 10^4
    - 0 <= lists[i].length <= 500
    - -10^4 <= lists[i][j] <= 10^4
    - lists[i] is sorted in ascending order.
    - The sum of lists[i].length will not exceed 10^4.

    Input:  lists = [[1, 4, 5], [1, 3, 4], [2, 6]]
    Output: [1, 1, 2, 3, 4, 4, 5, 6]
    Explanation: merging 1->4->5, 1->3->4 and 2->6 gives 1->1->2->3->4->4->5->6.

    Input:  lists = []
    Output: []

    Input:  lists = [[]]
    Output: []

    Input:  lists = [[-3, 0, 7], [], [-5, -3, 10]]
    Output: [-5, -3, -3, 0, 7, 10]

    Input:  lists = [[2]]
    Output: [2]

    Input:  lists = [[1, 2, 3], [4, 5, 6]]
    Output: [1, 2, 3, 4, 5, 6]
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
    cout << "[";
    for (ListNode* node = head; node; node = node->next) {
        if (node != head) cout << ", ";
        cout << node->val;
    }
    cout << "]" << endl;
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
    vector<vector<vector<int>>> tests = {
        {{1, 4, 5}, {1, 3, 4}, {2, 6}},
        {},
        {{}},
        {{-3, 0, 7}, {}, {-5, -3, 10}},
        {{2}},
        {{1, 2, 3}, {4, 5, 6}}
    };

    for (auto& test : tests) {
        vector<ListNode*> lists;
        for (auto& values : test) lists.push_back(build(values));
        ListNode* merged = mergeKLists(lists);
        print(merged);
        freeList(merged);
    }
    return 0;
}
