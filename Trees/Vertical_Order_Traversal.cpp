/*
    Vertical Order Traversal of a Binary Tree (LeetCode 987)

    The root is at (row 0, col 0); a left child is at (row + 1, col - 1) and a
    right child at (row + 1, col + 1). Return the columns from left to right,
    each listed top to bottom. Nodes in the same row and column are sorted by value.

    Input:  root = [3, 9, 20, null, null, 15, 7]
    Output: [[9], [3, 15], [20], [7]]

    Input:  root = [1, 2, 3, 4, 6, 5, 7]
    Output: [[4], [2], [1, 5, 6], [3], [7]]
*/

#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <map>
#include <set>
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

void collect(TreeNode* root, int row, int col, map<int, map<int, multiset<int>>>& nodes) {
    if (root == nullptr) return;
    nodes[col][row].insert(root->val);
    collect(root->left, row + 1, col - 1, nodes);
    collect(root->right, row + 1, col + 1, nodes);
}

// Ordered maps sort by column, then row; the multiset sorts equal positions by value: O(n log n)
vector<vector<int>> verticalTraversal(TreeNode* root) {
    map<int, map<int, multiset<int>>> nodes;
    collect(root, 0, 0, nodes);

    vector<vector<int>> result;
    for (auto& column : nodes) {
        vector<int> values;
        for (auto& row : column.second) {
            values.insert(values.end(), row.second.begin(), row.second.end());
        }
        result.push_back(values);
    }
    return result;
}

void print(const vector<vector<int>>& columns) {
    for (auto& column : columns) {
        cout << "[ ";
        for (int x : column) cout << x << " ";
        cout << "] ";
    }
    cout << endl;
}

int main() {
    TreeNode* a = build({3, 9, 20, N, N, 15, 7});
    TreeNode* b = build({1, 2, 3, 4, 6, 5, 7});

    print(verticalTraversal(a));
    print(verticalTraversal(b));

    freeTree(a);
    freeTree(b);
    return 0;
}
