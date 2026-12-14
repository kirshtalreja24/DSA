/*
    Lowest Common Ancestor of a Binary Tree (LeetCode 236)
    and of a Binary Search Tree (LeetCode 235)

    Given a binary tree (or a binary search tree), find the lowest common
    ancestor (LCA) of two given nodes p and q in the tree.

    According to the definition of LCA on Wikipedia: "The lowest common ancestor
    is defined between two nodes p and q as the lowest node in T that has both
    p and q as descendants (where we allow a node to be a descendant of itself)."

    Binary tree: root = [3, 5, 1, 6, 2, 0, 8, null, null, 7, 4]
        Input:  p = 5, q = 1      Output: 3
        Explanation: 5 and 1 are in different subtrees of the root 3.
        Input:  p = 5, q = 4      Output: 5
        Explanation: 5 is an ancestor of 4, and a node can be a descendant of itself.

    Binary tree: root = [1, 2]
        Input:  p = 1, q = 2      Output: 1

    Binary tree: root = [-1, 0, 3, -2, 4, null, null, 8]
        Input:  p = 8, q = 4      Output: 0

    BST: root = [6, 2, 8, 0, 4, 7, 9, null, null, 3, 5]
        Input:  p = 2, q = 8      Output: 6
        Input:  p = 2, q = 4      Output: 2
        Explanation: 2 is an ancestor of 4.

    Constraints (both problems):
    - The number of nodes in the tree is in the range [2, 10^5].
    - -10^9 <= Node.val <= 10^9
    - All Node.val are unique.
    - p != q
    - p and q will exist in the tree.
    - For LeetCode 235 the tree is a valid binary search tree.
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

// If p and q are found in different subtrees, this node is the LCA; otherwise pass up whichever side found one: O(n)
TreeNode* lcaBinaryTree(TreeNode* root, int p, int q) {
    if (root == nullptr || root->val == p || root->val == q) return root;

    TreeNode* left = lcaBinaryTree(root->left, p, q);
    TreeNode* right = lcaBinaryTree(root->right, p, q);
    if (left && right) return root;
    return left ? left : right;
}

// In a BST, go left while both are smaller and right while both are larger; the split point is the LCA: O(h)
TreeNode* lcaBST(TreeNode* root, int p, int q) {
    while (root) {
        if (p < root->val && q < root->val) root = root->left;
        else if (p > root->val && q > root->val) root = root->right;
        else return root;
    }
    return nullptr;
}

int main() {
    TreeNode* tree = build({3, 5, 1, 6, 2, 0, 8, N, N, 7, 4});
    cout << lcaBinaryTree(tree, 5, 1)->val << endl;
    cout << lcaBinaryTree(tree, 5, 4)->val << endl;

    TreeNode* small = build({1, 2});
    cout << lcaBinaryTree(small, 1, 2)->val << endl;

    TreeNode* negative = build({-1, 0, 3, -2, 4, N, N, 8});
    cout << lcaBinaryTree(negative, 8, 4)->val << endl;

    TreeNode* bst = build({6, 2, 8, 0, 4, 7, 9, N, N, 3, 5});
    cout << lcaBST(bst, 2, 8)->val << endl;
    cout << lcaBST(bst, 2, 4)->val << endl;

    freeTree(tree);
    freeTree(small);
    freeTree(negative);
    freeTree(bst);
    return 0;
}
