/*
    Reverse Linked List (LeetCode 206)

    Given the head of a singly linked list, reverse the list, and return the
    reversed list (its new head).

    Follow up: a linked list can be reversed either iteratively or
    recursively. Could you implement both? (Both are below; main prints the
    iterative result for each example, then checks that the recursive
    version gives the same lists.)

    Constraints:
      - The number of nodes in the list is in the range [0, 5000].
      - -5000 <= Node.val <= 5000

    Input:  head = [1, 2, 3, 4, 5]
    Output: [5, 4, 3, 2, 1]

    Input:  head = [1, 2]
    Output: [2, 1]

    Input:  head = []
    Output: []
    Explanation: an empty list stays empty.

    Input:  head = [7]
    Output: [7]
    Explanation: a single node is already its own reverse.

    Input:  head = [-1, 0, 3, 3]
    Output: [3, 3, 0, -1]

    After the five lists, main prints:
    recursive version matches: true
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

// Prints the list as [a, b, c], or [] when it is empty
void print(ListNode* head) {
    cout << "[";
    for (ListNode* curr = head; curr; curr = curr->next) {
        if (curr != head) cout << ", ";
        cout << curr->val;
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

// Copies the list values into a vector, used to compare the two versions
vector<int> toVector(ListNode* head) {
    vector<int> values;
    for (; head; head = head->next) values.push_back(head->val);
    return values;
}

// Iterative: point each node back to its previous node: O(n), O(1) space
ListNode* reverseIterative(ListNode* head) {
    ListNode* prev = nullptr;
    while (head) {
        ListNode* next = head->next;
        head->next = prev;
        prev = head;
        head = next;
    }
    return prev;
}

// Recursive: reverse the rest, then hang the current node after its old next node: O(n) stack space
ListNode* reverseRecursive(ListNode* head) {
    if (!head || !head->next) return head;

    ListNode* newHead = reverseRecursive(head->next);
    head->next->next = head;
    head->next = nullptr;
    return newHead;
}

int main() {
    vector<vector<int>> tests = {{1, 2, 3, 4, 5}, {1, 2}, {}, {7}, {-1, 0, 3, 3}};
    bool same = true;

    for (const vector<int>& t : tests) {
        ListNode* iterative = reverseIterative(build(t));
        ListNode* recursive = reverseRecursive(build(t));
        print(iterative);
        if (toVector(iterative) != toVector(recursive)) same = false;
        freeList(iterative);
        freeList(recursive);
    }

    cout << "recursive version matches: " << (same ? "true" : "false") << endl;
    return 0;
}
