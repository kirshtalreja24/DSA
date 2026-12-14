/*
    Balanced Binary Tree (LeetCode 110)

    A tree is height-balanced if, at every node, the heights of the left and
    right subtrees differ by at most one.

    Input:  root = [3, 9, 20, null, null, 15, 7]
    Output: true

    Input:  root = [1, 2, 2, 3, 3, null, null, 4, 4]
    Output: false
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
    TreeNode* a = build({3, 9, 20, N, N, 15, 7});
    TreeNode* b = build({1, 2, 2, 3, 3, N, N, 4, 4});

    cout << boolalpha;
    cout << isBalanced(a) << endl;
    cout << isBalanced(b) << endl;

    freeTree(a);
    freeTree(b);
    return 0;
}
