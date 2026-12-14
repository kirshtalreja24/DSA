/*
    Binary Tree Right Side View (LeetCode 199)

    Given the root of a binary tree, imagine yourself standing on the right side
    of it. Return the values of the nodes you can see ordered from top to bottom.

    At every depth you see exactly one node: the rightmost node of that level,
    even if it is a left child. An empty tree shows nothing.

    Input:  root = [1, 2, 3, null, 5, null, 4]
    Output: [1, 3, 4]

    Input:  root = [1, 2, 3, 4]
    Output: [1, 3, 4]
    Explanation: 4 is a left child, but it is the only node on its level.

    Input:  root = [1, 2, 3, 4, null, null, null, 5]
    Output: [1, 3, 4, 5]

    Input:  root = [1, null, 3]
    Output: [1, 3]

    Input:  root = []
    Output: []

    Input:  root = [-1, -2]
    Output: [-1, -2]

    Constraints:
    - The number of nodes in the tree is in the range [0, 100].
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

// DFS visiting the right child first; the first node reached at each depth is visible
void dfs(TreeNode* root, int depth, vector<int>& view) {
    if (root == nullptr) return;
    if (depth == (int)view.size()) view.push_back(root->val);
    dfs(root->right, depth + 1, view);
    dfs(root->left, depth + 1, view);
}

vector<int> rightSideView(TreeNode* root) {
    vector<int> view;
    dfs(root, 0, view);
    return view;
}

void print(const vector<int>& values) {
    cout << "[";
    for (size_t i = 0; i < values.size(); i++) {
        if (i > 0) cout << ", ";
        cout << values[i];
    }
    cout << "]" << endl;
}

int main() {
    vector<vector<int>> inputs = {
        {1, 2, 3, N, 5, N, 4},
        {1, 2, 3, 4},
        {1, 2, 3, 4, N, N, N, 5},
        {1, N, 3},
        {},
        {-1, -2}
    };

    for (auto& input : inputs) {
        TreeNode* root = build(input);
        print(rightSideView(root));
        freeTree(root);
    }
    return 0;
}
