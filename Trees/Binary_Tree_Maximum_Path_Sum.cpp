/*
    Binary Tree Maximum Path Sum (LeetCode 124)

    A path in a binary tree is a sequence of nodes where each pair of adjacent
    nodes in the sequence has an edge connecting them. A node can only appear in
    the sequence at most once. Note that the path does not need to pass through
    the root.

    The path sum of a path is the sum of the node's values in the path.

    Given the root of a binary tree, return the maximum path sum of any
    non-empty path.

    Input:  root = [1, 2, 3]
    Output: 6
    Explanation: the optimal path is 2 -> 1 -> 3 with a path sum of 2 + 1 + 3 = 6.

    Input:  root = [-10, 9, 20, null, null, 15, 7]
    Output: 42
    Explanation: the optimal path is 15 -> 20 -> 7 with a path sum of 15 + 20 + 7 = 42.

    Input:  root = [-3]
    Output: -3
    Explanation: the path must contain at least one node.

    Input:  root = [2, -1]
    Output: 2

    Input:  root = [-2, -1]
    Output: -1
    Explanation: all values are negative, so the best path is the single largest node.

    Input:  root = [5, 4, 8, 11, null, 13, 4, 7, 2, null, null, null, 1]
    Output: 48
    Explanation: the path 7 -> 11 -> 4 -> 5 -> 8 -> 13.

    Constraints:
    - The number of nodes in the tree is in the range [1, 3 * 10^4].
    - -1000 <= Node.val <= 1000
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
    vector<vector<int>> inputs = {
        {1, 2, 3},
        {-10, 9, 20, N, N, 15, 7},
        {-3},
        {2, -1},
        {-2, -1},
        {5, 4, 8, 11, N, 13, 4, 7, 2, N, N, N, 1}
    };

    for (auto& input : inputs) {
        TreeNode* root = build(input);
        cout << maxPathSum(root) << endl;
        freeTree(root);
    }
    return 0;
}
