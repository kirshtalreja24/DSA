/*
    Diameter of Binary Tree (LeetCode 543)

    Given the root of a binary tree, return the length of the diameter of the
    tree.

    The diameter of a binary tree is the length of the longest path between any
    two nodes in a tree. This path may or may not pass through the root.

    The length of a path between two nodes is represented by the number of
    edges between them.

    Input:  root = [1, 2, 3, 4, 5]
    Output: 3
    Explanation: 3 is the length of the path [4, 2, 1, 3] or [5, 2, 1, 3].

    Input:  root = [1, 2]
    Output: 1

    Input:  root = [1]
    Output: 0
    Explanation: a single node has no edges.

    Input:  root = [1, 2, null, 3, null, 4]
    Output: 3
    Explanation: the tree is a chain 1 - 2 - 3 - 4.

    Input:  root = [1, 2, null, 3, 4, 5, null, null, 6, 7, null, null, 8]
    Output: 6
    Explanation: the path 7 -> 5 -> 3 -> 2 -> 4 -> 6 -> 8 does not pass through the root.

    Constraints:
    - The number of nodes in the tree is in the range [1, 10^4].
    - -100 <= Node.val <= 100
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
    vector<vector<int>> inputs = {
        {1, 2, 3, 4, 5},
        {1, 2},
        {1},
        {1, 2, N, 3, N, 4},
        {1, 2, N, 3, 4, 5, N, N, 6, 7, N, N, 8}
    };

    for (auto& input : inputs) {
        TreeNode* root = build(input);
        cout << diameterOfBinaryTree(root) << endl;
        freeTree(root);
    }
    return 0;
}
