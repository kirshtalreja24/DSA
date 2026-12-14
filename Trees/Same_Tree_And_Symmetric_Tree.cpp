/*
    Same Tree (LeetCode 100) and Symmetric Tree (LeetCode 101)

    Same Tree: given the roots of two binary trees p and q, check if they are
    the same or not. Two binary trees are considered the same if they are
    structurally identical, and the nodes have the same value.
        Input:  p = [1, 2, 3], q = [1, 2, 3]       Output: true
        Input:  p = [1, 2], q = [1, null, 2]       Output: false
        Input:  p = [1, 2, 1], q = [1, 1, 2]       Output: false
        Input:  p = [], q = []                     Output: true
        Explanation: two empty trees are the same.

    Symmetric Tree: given the root of a binary tree, check whether it is a
    mirror of itself (i.e., symmetric around its center).
        Input:  root = [1, 2, 2, 3, 4, 4, 3]             Output: true
        Input:  root = [1, 2, 2, null, 3, null, 3]       Output: false
        Input:  root = [1]                               Output: true

    Constraints:
    - Same Tree: the number of nodes in both trees is in the range [0, 100],
      and -10^4 <= Node.val <= 10^4.
    - Symmetric Tree: the number of nodes in the tree is in the range [1, 1000],
      and -100 <= Node.val <= 100.
*/

#include <iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

const int N = INT_MIN;  // marks a missing node in the level order input

// Builds a tree from its level order array (LeetCode format)
TreeNode* build(const vector<int>& a) {
    if (a.empty() || a[0] == N) return nullptr;

    TreeNode* root = new TreeNode(a[0]);
    queue<TreeNode*> q;
    q.push(root);
    size_t i = 1;
    while (!q.empty() && i < a.size()) {
        TreeNode* node = q.front();
        q.pop();
        if (i < a.size() && a[i] != N) {
            node->left = new TreeNode(a[i]);
            q.push(node->left);
        }
        i++;
        if (i < a.size() && a[i] != N) {
            node->right = new TreeNode(a[i]);
            q.push(node->right);
        }
        i++;
    }
    return root;
}

void freeTree(TreeNode* root) {
    if (root == nullptr) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

bool isSameTree(TreeNode* p, TreeNode* q) {
    if (p == nullptr || q == nullptr) return p == q;
    return p->val == q->val && isSameTree(p->left, q->left) && isSameTree(p->right, q->right);
}

// Two subtrees mirror each other if their roots match and outer and inner children mirror each other
bool isMirror(TreeNode* a, TreeNode* b) {
    if (a == nullptr || b == nullptr) return a == b;
    return a->val == b->val && isMirror(a->left, b->right) && isMirror(a->right, b->left);
}

bool isSymmetric(TreeNode* root) {
    return root == nullptr || isMirror(root->left, root->right);
}

int main() {
    vector<vector<int>> pInputs = {{1, 2, 3}, {1, 2}, {1, 2, 1}, {}};
    vector<vector<int>> qInputs = {{1, 2, 3}, {1, N, 2}, {1, 1, 2}, {}};
    vector<vector<int>> symInputs = {{1, 2, 2, 3, 4, 4, 3}, {1, 2, 2, N, 3, N, 3}, {1}};

    cout << boolalpha;
    for (size_t i = 0; i < pInputs.size(); i++) {
        TreeNode* p = build(pInputs[i]);
        TreeNode* q = build(qInputs[i]);
        cout << isSameTree(p, q) << endl;
        freeTree(p);
        freeTree(q);
    }
    for (auto& input : symInputs) {
        TreeNode* root = build(input);
        cout << isSymmetric(root) << endl;
        freeTree(root);
    }
    return 0;
}
