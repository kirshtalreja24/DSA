/*
    Balanced Binary Tree (LeetCode 110)

    Given a binary tree, determine if it is height-balanced.

    A height-balanced binary tree is a binary tree in which the depth of the
    two subtrees of every node never differs by more than one. The height of an
    empty tree is 0, so an empty tree is balanced.

    Input:  root = [3, 9, 20, null, null, 15, 7]
    Output: true

    Input:  root = [1, 2, 2, 3, 3, null, null, 4, 4]
    Output: false
    Explanation: at the root the left subtree has height 3 and the right subtree has height 1.

    Input:  root = []
    Output: true

    Input:  root = [1, null, 2, null, 3]
    Output: false
    Explanation: the root has an empty left subtree and a right subtree of height 2.

    Input:  root = [1, 2, 3, 4, 5, 6, null, 8]
    Output: true

    Constraints:
    - The number of nodes in the tree is in the range [0, 5000].
    - -10^4 <= Node.val <= 10^4
*/

#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <algorithm>
#include <cstdlib>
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

// Returns the height, or -1 as soon as some subtree is unbalanced: O(n)
int checkHeight(TreeNode* root) {
    if (root == nullptr) return 0;

    int left = checkHeight(root->left);
    if (left == -1) return -1;
    int right = checkHeight(root->right);
    if (right == -1) return -1;

    if (abs(left - right) > 1) return -1;
    return 1 + max(left, right);
}

bool isBalanced(TreeNode* root) {
    return checkHeight(root) != -1;
}

int main() {
    vector<vector<int>> inputs = {
        {3, 9, 20, N, N, 15, 7},
        {1, 2, 2, 3, 3, N, N, 4, 4},
        {},
        {1, N, 2, N, 3},
        {1, 2, 3, 4, 5, 6, N, 8}
    };

    cout << boolalpha;
    for (auto& input : inputs) {
        TreeNode* root = build(input);
        cout << isBalanced(root) << endl;
        freeTree(root);
    }
    return 0;
}
