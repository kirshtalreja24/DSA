/*
    Binary Tree Zigzag Level Order Traversal (LeetCode 103)

    Given the root of a binary tree, return the zigzag level order traversal of
    its nodes' values (i.e., from left to right, then right to left for the next
    level and alternate between).

    Input:  root = [3, 9, 20, null, null, 15, 7]
    Output: [[3], [20, 9], [15, 7]]

    Input:  root = [1]
    Output: [[1]]

    Input:  root = []
    Output: []

    Input:  root = [1, 2, 3, 4, null, null, 5]
    Output: [[1], [3, 2], [4, 5]]

    Input:  root = [-1, -2, -3, -4, -5, -6, -7, -8]
    Output: [[-1], [-3, -2], [-4, -5, -6, -7], [-8]]

    Constraints:
    - The number of nodes in the tree is in the range [0, 2000].
    - -100 <= Node.val <= 100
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

// Normal BFS; each level is written into its vector from the left or from the right
vector<vector<int>> zigzagLevelOrder(TreeNode* root) {
    vector<vector<int>> result;
    if (root == nullptr) return result;

    queue<TreeNode*> q;
    q.push(root);
    bool leftToRight = true;

    while (!q.empty()) {
        int size = q.size();
        vector<int> level(size);
        for (int i = 0; i < size; i++) {
            TreeNode* node = q.front();
            q.pop();
            level[leftToRight ? i : size - 1 - i] = node->val;
            if (node->left) q.push(node->left);
            if (node->right) q.push(node->right);
        }
        result.push_back(level);
        leftToRight = !leftToRight;
    }
    return result;
}

void print(const vector<vector<int>>& levels) {
    cout << "[";
    for (size_t i = 0; i < levels.size(); i++) {
        if (i > 0) cout << ", ";
        cout << "[";
        for (size_t j = 0; j < levels[i].size(); j++) {
            if (j > 0) cout << ", ";
            cout << levels[i][j];
        }
        cout << "]";
    }
    cout << "]" << endl;
}

int main() {
    vector<vector<int>> inputs = {
        {3, 9, 20, N, N, 15, 7},
        {1},
        {},
        {1, 2, 3, 4, N, N, 5},
        {-1, -2, -3, -4, -5, -6, -7, -8}
    };

    for (auto& input : inputs) {
        TreeNode* root = build(input);
        print(zigzagLevelOrder(root));
        freeTree(root);
    }
    return 0;
}
