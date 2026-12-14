/*
    Binary Tree Right Side View (LeetCode 199)

    Return the values of the nodes you can see when standing on the right side
    of the tree, from top to bottom.

    Input:  root = [1, 2, 3, null, 5, null, 4]
    Output: [1, 3, 4]

    Input:  root = [1, 2, 3, 4]
    Output: [1, 3, 4]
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

int main() {
    TreeNode* a = build({1, 2, 3, N, 5, N, 4});
    TreeNode* b = build({1, 2, 3, 4});

    for (int x : rightSideView(a)) cout << x << " ";
    cout << endl;
    for (int x : rightSideView(b)) cout << x << " ";
    cout << endl;

    freeTree(a);
    freeTree(b);
    return 0;
}
