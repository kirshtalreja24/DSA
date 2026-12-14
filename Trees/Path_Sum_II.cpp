/*
    Path Sum (LeetCode 112) and Path Sum II (LeetCode 113)

    Path Sum: given the root of a binary tree and an integer targetSum, return
    true if the tree has a root-to-leaf path such that adding up all the values
    along the path equals targetSum.

    Path Sum II: given the root of a binary tree and an integer targetSum,
    return all root-to-leaf paths where the sum of the node values in the path
    equals targetSum. Each path is returned as a list of the node values, not
    node references.

    A root-to-leaf path is a path starting from the root and ending at any leaf
    node. A leaf is a node with no children. An empty tree has no paths.

    Each example prints the Path Sum answer, then the Path Sum II answer.

    Input:  root = [5, 4, 8, 11, null, 13, 4, 7, 2, null, null, 5, 1], targetSum = 22
    Output: true
            [[5, 4, 11, 2], [5, 8, 4, 5]]

    Input:  root = [1, 2, 3], targetSum = 5
    Output: false
            []
    Explanation: the root-to-leaf paths are 1 -> 2 (sum 3) and 1 -> 3 (sum 4).

    Input:  root = [1, 2], targetSum = 0
    Output: false
            []

    Input:  root = [], targetSum = 0
    Output: false
            []
    Explanation: an empty tree has no root-to-leaf paths.

    Input:  root = [-2, null, -3], targetSum = -5
    Output: true
            [[-2, -3]]

    Input:  root = [1, 2, 2], targetSum = 3
    Output: true
            [[1, 2], [1, 2]]
    Explanation: two different leaves give the same values.

    Constraints:
    - The number of nodes in the tree is in the range [0, 5000].
    - -1000 <= Node.val <= 1000
    - -1000 <= targetSum <= 1000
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

void print(const vector<vector<int>>& paths) {
    cout << "[";
    for (size_t i = 0; i < paths.size(); i++) {
        if (i > 0) cout << ", ";
        cout << "[";
        for (size_t j = 0; j < paths[i].size(); j++) {
            if (j > 0) cout << ", ";
            cout << paths[i][j];
        }
        cout << "]";
    }
    cout << "]" << endl;
}

int main() {
    vector<vector<int>> inputs = {
        {5, 4, 8, 11, N, 13, 4, 7, 2, N, N, 5, 1},
        {1, 2, 3},
        {1, 2},
        {},
        {-2, N, -3},
        {1, 2, 2}
    };
    vector<int> targets = {22, 5, 0, 0, -5, 3};

    cout << boolalpha;
    for (size_t i = 0; i < inputs.size(); i++) {
        TreeNode* root = build(inputs[i]);
        cout << hasPathSum(root, targets[i]) << endl;
        print(pathSum(root, targets[i]));
        freeTree(root);
    }
    return 0;
}
