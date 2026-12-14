/*
    Linked List Cycle (LeetCode 141) and Linked List Cycle II (LeetCode 142)

    Given head, the head of a linked list:
      - LeetCode 141: determine if the linked list has a cycle in it. Return
        true if there is a cycle, otherwise return false.
      - LeetCode 142: return the node where the cycle begins. If there is no
        cycle, return null.

    There is a cycle in a linked list if some node in the list can be reached
    again by continuously following the next pointer. Internally, pos is used
    to denote the index (0-indexed) of the node that the tail's next pointer is
    connected to; pos is -1 if there is no cycle. pos is not passed as a
    parameter, only head is.

    Do not modify the linked list.

    Follow up: can you solve it using O(1) (constant) memory?

    Constraints:
      - The number of nodes in the list is in the range [0, 10^4].
      - -10^5 <= Node.val <= 10^5
      - pos is -1 or a valid index in the linked list.

    Input:  head = [3, 2, 0, -4], the tail connects back to the node at index 1
    Output: has cycle = true, cycle starts at node with value 2

    Input:  head = [1, 2], no cycle
    Output: has cycle = false

    Input:  head = [1, 2], the tail connects back to the node at index 0
    Output: has cycle = true, cycle starts at node with value 1
    Explanation: the cycle starts at the head

    Input:  head = [1], the node points to itself (pos = 0)
    Output: has cycle = true, cycle starts at node with value 1

    Input:  head = [1], no cycle
    Output: has cycle = false

    Input:  head = [], no cycle
    Output: has cycle = false
*/

#include <iostream>
#include <vector>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

// Builds a list whose tail links back to the node at index pos (-1 for no cycle)
vector<ListNode*> buildWithCycle(const vector<int>& values, int pos) {
    vector<ListNode*> nodes;
    for (int v : values) nodes.push_back(new ListNode(v));
    for (int i = 0; i + 1 < (int)nodes.size(); i++) nodes[i]->next = nodes[i + 1];
    if (pos >= 0) nodes.back()->next = nodes[pos];
    return nodes;
}

void freeNodes(const vector<ListNode*>& nodes) {
    for (ListNode* node : nodes) delete node;
}

// Floyd's algorithm: if there is a cycle, the fast pointer eventually catches the slow one
bool hasCycle(ListNode* head) {
    ListNode* slow = head;
    ListNode* fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) return true;
    }
    return false;
}

// After they meet, a pointer from the head and one from the meeting point
// move one step at a time and meet exactly at the start of the cycle
ListNode* detectCycle(ListNode* head) {
    ListNode* slow = head;
    ListNode* fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) {
            ListNode* start = head;
            while (start != slow) {
                start = start->next;
                slow = slow->next;
            }
            return start;
        }
    }
    return nullptr;
}

// Builds the list, prints the result of both checks and frees it
void run(const vector<int>& values, int pos) {
    vector<ListNode*> nodes = buildWithCycle(values, pos);
    ListNode* head = nodes.empty() ? nullptr : nodes[0];

    cout << "has cycle = " << hasCycle(head);
    ListNode* start = detectCycle(head);
    if (start) cout << ", cycle starts at node with value " << start->val;
    cout << endl;

    freeNodes(nodes);
}

int main() {
    cout << boolalpha;
    run({3, 2, 0, -4}, 1);
    run({1, 2}, -1);
    run({1, 2}, 0);
    run({1}, 0);
    run({1}, -1);
    run({}, -1);
    return 0;
}
