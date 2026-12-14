/*
    Vertical Order Traversal of a Binary Tree (LeetCode 987)

    Given the root of a binary tree, calculate the vertical order traversal of
    the binary tree.

    For each node at position (row, col), its left and right children will be at
    positions (row + 1, col - 1) and (row + 1, col + 1) respectively. The root of
    the tree is at (0, 0).

    The vertical order traversal of a binary tree is a list of top-to-bottom
    orderings for each column index starting from the leftmost column and ending
    on the rightmost column. There may be multiple nodes in the same row and same
    column. In such a case, sort these nodes by their values.

    Return the vertical order traversal of the binary tree.

    Input:  root = [3, 9, 20, null, null, 15, 7]
    Output: [[9], [3, 15], [20], [7]]
    Explanation: column -1 has 9, column 0 has 3 then 15, column 1 has 20, column 2 has 7.

    Input:  root = [1, 2, 3, 4, 6, 5, 7]
    Output: [[4], [2], [1, 5, 6], [3], [7]]
    Explanation: 5 and 6 share row 2 and column 0, so they are sorted by value.

    Input:  root = [1, 2, 3, 4, 5, 6, 7]
    Output: [[4], [2], [1, 5, 6], [3], [7]]

    Input:  root = [1]
    Output: [[1]]

    Input:  root = [1, 2, null, 3]
    Output: [[3], [2], [1]]

    Constraints:
    - The number of nodes in the tree is in the range [1, 1000].
    - 0 <= Node.val <= 1000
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
    cout << "[";
    for (size_t i = 0; i < columns.size(); i++) {
        if (i > 0) cout << ", ";
        cout << "[";
        for (size_t j = 0; j < columns[i].size(); j++) {
            if (j > 0) cout << ", ";
            cout << columns[i][j];
        }
        cout << "]";
    }
    cout << "]" << endl;
}

int main() {
    vector<vector<int>> inputs = {
        {3, 9, 20, N, N, 15, 7},
        {1, 2, 3, 4, 6, 5, 7},
        {1, 2, 3, 4, 5, 6, 7},
        {1},
        {1, 2, N, 3}
    };

    for (auto& input : inputs) {
        TreeNode* root = build(input);
        print(verticalTraversal(root));
        freeTree(root);
    }
    return 0;
}
