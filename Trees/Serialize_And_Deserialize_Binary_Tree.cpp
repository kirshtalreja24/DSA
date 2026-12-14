/*
    Serialize and Deserialize Binary Tree (LeetCode 297)

    Serialization is the process of converting a data structure or object into
    a sequence of bits so that it can be stored in a file or memory buffer, or
    transmitted across a network connection link to be reconstructed later in
    the same or another computer environment.

    Design an algorithm to serialize and deserialize a binary tree. There is no
    restriction on how the algorithm should work. You just need to ensure that a
    binary tree can be serialized to a string and this string can be
    deserialized to the original tree structure.

    Here the string is the level order traversal with # for a missing child and
    commas between values; an empty tree is the empty string. Each example
    prints the serialized string, then whether deserializing it and serializing
    again gives the same string.

    Input:  root = [1, 2, 3, null, null, 4, 5]
    Output: serialized = "1,2,3,#,#,4,5,#,#,#,#"
            round trip matches: true

    Input:  root = []
    Output: serialized = ""
            round trip matches: true

    Input:  root = [1]
    Output: serialized = "1,#,#"
            round trip matches: true

    Input:  root = [-1, -2]
    Output: serialized = "-1,-2,#,#,#"
            round trip matches: true

    Input:  root = [1, null, 2, null, 3]
    Output: serialized = "1,#,2,#,3,#,#"
            round trip matches: true

    Constraints:
    - The number of nodes in the tree is in the range [0, 10^4].
    - -1000 <= Node.val <= 1000
*/

#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <string>
#include <sstream>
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

string serialize(TreeNode* root) {
    if (root == nullptr) return "";

    string result;
    queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        TreeNode* node = q.front();
        q.pop();
        if (!result.empty()) result += ",";

        if (node == nullptr) {
            result += "#";
        } else {
            result += to_string(node->val);
            q.push(node->left);
            q.push(node->right);
        }
    }
    return result;
}

// Reads the values in the same level order and attaches two children to each real node
TreeNode* deserialize(const string& data) {
    if (data.empty()) return nullptr;

    stringstream ss(data);
    string token;
    getline(ss, token, ',');
    TreeNode* root = new TreeNode(stoi(token));

    queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        TreeNode* node = q.front();
        q.pop();

        if (getline(ss, token, ',') && token != "#") {
            node->left = new TreeNode(stoi(token));
            q.push(node->left);
        }
        if (getline(ss, token, ',') && token != "#") {
            node->right = new TreeNode(stoi(token));
            q.push(node->right);
        }
    }
    return root;
}

int main() {
    vector<vector<int>> inputs = {
        {1, 2, 3, N, N, 4, 5},
        {},
        {1},
        {-1, -2},
        {1, N, 2, N, 3}
    };

    for (auto& input : inputs) {
        TreeNode* root = build(input);
        string data = serialize(root);
        cout << "serialized = \"" << data << "\"" << endl;

        TreeNode* copy = deserialize(data);
        cout << "round trip matches: " << (serialize(copy) == data ? "true" : "false") << endl;

        freeTree(root);
        freeTree(copy);
    }
    return 0;
}
