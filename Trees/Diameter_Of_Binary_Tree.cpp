/*
    Diameter of Binary Tree (LeetCode 543)

    Return the length (number of edges) of the longest path between any two
    nodes. The path may or may not pass through the root.

    Input:  root = [1, 2, 3, 4, 5]
    Output: 3
    (the path 4 -> 2 -> 1 -> 3)
*/

#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <algorithm>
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

// Returns the height; the longest path through a node is leftHeight + rightHeight: O(n)
int height(TreeNode* root, int& diameter) {
    if (root == nullptr) return 0;

    int left = height(root->left, diameter);
    int right = height(root->right, diameter);
    diameter = max(diameter, left + right);
    return 1 + max(left, right);
}

int diameterOfBinaryTree(TreeNode* root) {
    int diameter = 0;
    height(root, diameter);
    return diameter;
}

int main() {
    TreeNode* root = build({1, 2, 3, 4, 5});
    cout << diameterOfBinaryTree(root) << endl;
    freeTree(root);
    return 0;
}
