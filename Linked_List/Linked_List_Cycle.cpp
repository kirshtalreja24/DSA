/*
    Linked List Cycle (LeetCode 141) and Linked List Cycle II (LeetCode 142)

    Detect whether the list has a cycle, and if it does, return the node where
    the cycle begins.

    Input:  head = [3, 2, 0, -4], the tail connects back to the node at index 1
    Output: has cycle = true, cycle starts at node with value 2

    Input:  head = [1, 2], no cycle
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

int main() {
    cout << boolalpha;

    vector<ListNode*> a = buildWithCycle({3, 2, 0, -4}, 1);
    cout << "has cycle = " << hasCycle(a[0]) << ", cycle starts at node with value " << detectCycle(a[0])->val << endl;

    vector<ListNode*> b = buildWithCycle({1, 2}, -1);
    cout << "has cycle = " << hasCycle(b[0]) << endl;

    freeNodes(a);
    freeNodes(b);
    return 0;
}
