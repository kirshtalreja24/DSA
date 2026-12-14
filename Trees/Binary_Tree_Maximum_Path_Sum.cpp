/*
    Binary Tree Maximum Path Sum (LeetCode 124)

    A path is any sequence of connected nodes, each used at most once; it does not
    have to pass through the root. Return the maximum sum of any non-empty path.

    Input:  root = [1, 2, 3]
    Output: 6

    Input:  root = [-10, 9, 20, null, null, 15, 7]
    Output: 42
    (15 -> 20 -> 7)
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

// Returns the best path going down from root on one side (negative branches are dropped).
// The best path bending at root uses both sides and updates the answer: O(n)
int maxGain(TreeNode* root, int& best) {
    if (root == nullptr) return 0;

    int left = max(0, maxGain(root->left, best));
    int right = max(0, maxGain(root->right, best));
    best = max(best, root->val + left + right);
    return root->val + max(left, right);
}

int maxPathSum(TreeNode* root) {
    int best = INT_MIN;
    maxGain(root, best);
    return best;
}

int main() {
    TreeNode* a = build({1, 2, 3});
    TreeNode* b = build({-10, 9, 20, N, N, 15, 7});

    cout << maxPathSum(a) << endl;
    cout << maxPathSum(b) << endl;

    freeTree(a);
    freeTree(b);
    return 0;
}
