/*
    Intersection of Two Linked Lists (LeetCode 160)

    Given the heads of two singly linked lists headA and headB, return the node
    at which the two lists intersect. If the two linked lists have no
    intersection at all, return null.

    Two lists intersect when they share the same node (the same object in
    memory, not just an equal value); from that node on, both lists continue
    through the same nodes to the end.

    The test cases are generated so that there are no cycles anywhere in the
    linked structure. The lists must keep their original structure after the
    function returns.

    The judge builds the lists from:
      - intersectVal: the value of the node where they intersect (0 if none)
      - listA, listB: the values of the two lists
      - skipA, skipB: how many nodes to skip in listA / listB to reach the
        intersected node
    Only headA and headB are passed to the function.

    Follow up: could you write a solution that runs in O(m + n) time and uses
    only O(1) memory?

    Constraints:
      - The number of nodes of listA is m and of listB is n.
      - 1 <= m, n <= 3 * 10^4
      - 1 <= Node.val <= 10^5
      - 0 <= skipA <= m
      - 0 <= skipB <= n
      - intersectVal is 0 if listA and listB do not intersect.
      - intersectVal == listA[skipA] == listB[skipB] if they intersect.

    Input:  listA = [4, 1, 8, 4, 5], listB = [5, 6, 1, 8, 4, 5], skipA = 2, skipB = 3
            (the lists share the nodes [8, 4, 5])
    Output: 8
    Explanation: the two 1s are different nodes; the first shared node is 8

    Input:  listA = [1, 9, 1, 2, 4], listB = [3, 2, 4], skipA = 3, skipB = 1
            (the lists share the nodes [2, 4])
    Output: 2

    Input:  listA = [2, 6, 4], listB = [1, 5], skipA = 3, skipB = 2
    Output: No intersection

    Input:  listA = [1], listB = [1], skipA = 0, skipB = 0
            (both heads are the same single node)
    Output: 1

    Input:  listA = [3], listB = [2, 3], skipA = 0, skipB = 1
            (listA is the tail of listB)
    Output: 3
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

// Returns the last node of the list, or null for an empty list
ListNode* lastNode(ListNode* head) {
    while (head && head->next) head = head->next;
    return head;
}

void freeList(ListNode* head) {
    while (head) {
        ListNode* next = head->next;
        delete head;
        head = next;
    }
}

// Each pointer walks its own list then switches to the other; both travel lenA + lenB
// steps, so they line up at the intersection (or both reach null together)
ListNode* getIntersectionNode(ListNode* headA, ListNode* headB) {
    ListNode* a = headA;
    ListNode* b = headB;
    while (a != b) {
        a = a ? a->next : headB;
        b = b ? b->next : headA;
    }
    return a;
}

// Builds both lists sharing the nodes from skipA / skipB onward, prints the result and frees them
void run(const vector<int>& a, const vector<int>& b, int skipA, int skipB) {
    ListNode* common = build(vector<int>(a.begin() + skipA, a.end()));
    ListNode* headA = build(vector<int>(a.begin(), a.begin() + skipA));
    ListNode* headB = build(vector<int>(b.begin(), b.begin() + skipB));
    ListNode* tailA = lastNode(headA);
    ListNode* tailB = lastNode(headB);
    if (tailA) tailA->next = common;
    else headA = common;
    if (tailB) tailB->next = common;
    else headB = common;

    ListNode* meet = getIntersectionNode(headA, headB);
    if (meet) cout << meet->val << endl;
    else cout << "No intersection" << endl;

    // Detach the shared part before freeing so it is deleted only once
    if (tailA) {
        tailA->next = nullptr;
        freeList(headA);
    }
    if (tailB) {
        tailB->next = nullptr;
        freeList(headB);
    }
    freeList(common);
}

int main() {
    run({4, 1, 8, 4, 5}, {5, 6, 1, 8, 4, 5}, 2, 3);
    run({1, 9, 1, 2, 4}, {3, 2, 4}, 3, 1);
    run({2, 6, 4}, {1, 5}, 3, 2);
    run({1}, {1}, 0, 0);
    run({3}, {2, 3}, 0, 1);
    return 0;
}
