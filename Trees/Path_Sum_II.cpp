/*
    Path Sum (LeetCode 112) and Path Sum II (LeetCode 113)

    Path Sum: return true if some root-to-leaf path adds up to targetSum.
    Path Sum II: return every root-to-leaf path that adds up to targetSum.

    Input:  root = [5, 4, 8, 11, null, 13, 4, 7, 2, null, null, 5, 1], targetSum = 22
    Output: true
            [[5, 4, 11, 2], [5, 8, 4, 5]]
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

bool hasPathSum(TreeNode* root, int target) {
    if (root == nullptr) return false;
    if (root->left == nullptr && root->right == nullptr) return root->val == target;
    return hasPathSum(root->left, target - root->val) || hasPathSum(root->right, target - root->val);
}

// Backtracking: add the node to the path, explore both children, then remove it
void collectPaths(TreeNode* root, int remaining, vector<int>& path, vector<vector<int>>& result) {
    if (root == nullptr) return;

    path.push_back(root->val);
    remaining -= root->val;
    if (root->left == nullptr && root->right == nullptr && remaining == 0) {
        result.push_back(path);
    } else {
        collectPaths(root->left, remaining, path, result);
        collectPaths(root->right, remaining, path, result);
    }
    path.pop_back();
}

vector<vector<int>> pathSum(TreeNode* root, int target) {
    vector<vector<int>> result;
    vector<int> path;
    collectPaths(root, target, path, result);
    return result;
}

int main() {
    TreeNode* root = build({5, 4, 8, 11, N, 13, 4, 7, 2, N, N, 5, 1});

    cout << boolalpha << hasPathSum(root, 22) << endl;
    for (auto& path : pathSum(root, 22)) {
        for (int x : path) cout << x << " ";
        cout << endl;
    }

    freeTree(root);
    return 0;
}
