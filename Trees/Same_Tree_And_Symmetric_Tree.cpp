/*
    Same Tree (LeetCode 100) and Symmetric Tree (LeetCode 101)

    Same Tree: return true if two trees have the same structure and values.
        Input:  p = [1, 2, 3], q = [1, 2, 3]       Output: true
        Input:  p = [1, 2], q = [1, null, 2]       Output: false

    Symmetric Tree: return true if the tree is a mirror of itself.
        Input:  root = [1, 2, 2, 3, 4, 4, 3]             Output: true
        Input:  root = [1, 2, 2, null, 3, null, 3]       Output: false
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
    TreeNode* p1 = build({1, 2, 3});
    TreeNode* q1 = build({1, 2, 3});
    TreeNode* p2 = build({1, 2});
    TreeNode* q2 = build({1, N, 2});
    TreeNode* s1 = build({1, 2, 2, 3, 4, 4, 3});
    TreeNode* s2 = build({1, 2, 2, N, 3, N, 3});

    cout << boolalpha;
    cout << isSameTree(p1, q1) << endl;
    cout << isSameTree(p2, q2) << endl;
    cout << isSymmetric(s1) << endl;
    cout << isSymmetric(s2) << endl;

    for (TreeNode* t : {p1, q1, p2, q2, s1, s2}) freeTree(t);
    return 0;
}
