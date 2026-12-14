#include <iostream>
#include <vector>
#include <stack>
#include <queue>
#include <climits>
#include <map>
#include <utility>
#include <algorithm>
using namespace std;

class Node {
public:
    int data;
    Node* left;
    Node* right;

    Node(int data) {
        this->data = data;
        left = nullptr;
        right = nullptr;
    }
};

// Builds a tree from user input in preorder, -1 means no node
Node* buildTree() {
    int d;
    cout << "Enter the data (-1 for no node): ";
    cin >> d;
    if (d == -1) return nullptr;

    Node* root = new Node(d);
    cout << "Left of " << d << ": ";
    root->left = buildTree();
    cout << "Right of " << d << ": ";
    root->right = buildTree();
    return root;
}

// Builds a tree from its level order array, -1 means no node
Node* convertArrToBT(const vector<int>& arr) {
    if (arr.empty() || arr[0] == -1) return nullptr;

    Node* root = new Node(arr[0]);
    queue<Node*> q;
    q.push(root);

    int i = 1;
    while (!q.empty() && i < (int)arr.size()) {
        Node* curr = q.front();
        q.pop();

        if (i < (int)arr.size() && arr[i] != -1) {
            curr->left = new Node(arr[i]);
            q.push(curr->left);
        }
        i++;

        if (i < (int)arr.size() && arr[i] != -1) {
            curr->right = new Node(arr[i]);
            q.push(curr->right);
        }
        i++;
    }
    return root;
}

// Prints the tree level by level, one level per line
void levelOrder(Node* root) {
    if (root == nullptr) return;

    queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        int levelSize = q.size();
        for (int i = 0; i < levelSize; i++) {
            Node* temp = q.front();
            q.pop();
            cout << temp->data << " ";

            if (temp->left) q.push(temp->left);
            if (temp->right) q.push(temp->right);
        }
        cout << endl;
    }
}

// Left, Node, Right
void inorder(Node* root) {
    if (root == nullptr) return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

void inorderIterative(Node* root) {
    stack<Node*> s;
    Node* curr = root;

    while (curr != nullptr || !s.empty()) {
        while (curr != nullptr) {
            s.push(curr);
            curr = curr->left;
        }
        curr = s.top();
        s.pop();
        cout << curr->data << " ";
        curr = curr->right;
    }
}

// Node, Left, Right
void preorder(Node* root) {
    if (root == nullptr) return;
    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}

void preorderIterative(Node* root) {
    if (root == nullptr) return;

    stack<Node*> s;
    s.push(root);
    while (!s.empty()) {
        Node* curr = s.top();
        s.pop();
        cout << curr->data << " ";

        if (curr->right) s.push(curr->right);
        if (curr->left) s.push(curr->left);
    }
}

// Left, Right, Node
void postorder(Node* root) {
    if (root == nullptr) return;
    postorder(root->left);
    postorder(root->right);
    cout << root->data << " ";
}

// Uses two stacks: the second one ends up in postorder
void postorderIterative(Node* root) {
    if (root == nullptr) return;

    stack<Node*> s1, s2;
    s1.push(root);
    while (!s1.empty()) {
        Node* node = s1.top();
        s1.pop();
        s2.push(node);

        if (node->left) s1.push(node->left);
        if (node->right) s1.push(node->right);
    }

    while (!s2.empty()) {
        cout << s2.top()->data << " ";
        s2.pop();
    }
}

int countLeafNodes(Node* root) {
    if (root == nullptr) return 0;
    if (root->left == nullptr && root->right == nullptr) return 1;
    return countLeafNodes(root->left) + countLeafNodes(root->right);
}

// Recursive maximum depth
int maxDepth(Node* root) {
    if (root == nullptr) return 0;
    return 1 + max(maxDepth(root->left), maxDepth(root->right));
}

// Maximum depth by counting levels in a level order traversal
int maxDepthIterative(Node* root) {
    if (root == nullptr) return 0;

    queue<Node*> q;
    q.push(root);
    int depth = 0;

    while (!q.empty()) {
        int levelSize = q.size();
        for (int i = 0; i < levelSize; i++) {
            Node* temp = q.front();
            q.pop();
            if (temp->left) q.push(temp->left);
            if (temp->right) q.push(temp->right);
        }
        depth++;
    }
    return depth;
}

int countNodes(Node* root) {
    if (root == nullptr) return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}

int sumOfNodes(Node* root) {
    if (root == nullptr) return 0;
    return root->data + sumOfNodes(root->left) + sumOfNodes(root->right);
}

int findMax(Node* root) {
    if (root == nullptr) return INT_MIN;
    return max(root->data, max(findMax(root->left), findMax(root->right)));
}

int findMin(Node* root) {
    if (root == nullptr) return INT_MAX;
    return min(root->data, min(findMin(root->left), findMin(root->right)));
}

// Searches every node, since a plain binary tree has no ordering
bool search(Node* root, int key) {
    if (root == nullptr) return false;
    if (root->data == key) return true;
    return search(root->left, key) || search(root->right, key);
}

// Swaps the left and right child of every node (LeetCode 226, Invert Binary Tree)
void mirror(Node* root) {
    if (root == nullptr) return;
    swap(root->left, root->right);
    mirror(root->left);
    mirror(root->right);
}

// Inorder in O(1) extra space: temporarily links each inorder predecessor back to its node
void morrisInorder(Node* root) {
    Node* curr = root;
    while (curr) {
        if (curr->left == nullptr) {
            cout << curr->data << " ";
            curr = curr->right;
            continue;
        }

        Node* pred = curr->left;
        while (pred->right && pred->right != curr) pred = pred->right;

        if (pred->right == nullptr) {
            pred->right = curr;
            curr = curr->left;
        } else {
            pred->right = nullptr;
            cout << curr->data << " ";
            curr = curr->right;
        }
    }
}

// First node of every level
void leftView(Node* root) {
    if (root == nullptr) return;

    queue<Node*> q;
    q.push(root);
    while (!q.empty()) {
        int levelSize = q.size();
        for (int i = 0; i < levelSize; i++) {
            Node* temp = q.front();
            q.pop();
            if (i == 0) cout << temp->data << " ";
            if (temp->left) q.push(temp->left);
            if (temp->right) q.push(temp->right);
        }
    }
}

// Level order with horizontal distances (root 0, left -1, right +1).
// Top view keeps the first node seen at each distance, bottom view the last one
void topAndBottomView(Node* root, bool top) {
    if (root == nullptr) return;

    map<int, int> view;
    queue<pair<Node*, int>> q;
    q.push({root, 0});
    while (!q.empty()) {
        Node* node = q.front().first;
        int hd = q.front().second;
        q.pop();

        if (!top || !view.count(hd)) view[hd] = node->data;
        if (node->left) q.push({node->left, hd - 1});
        if (node->right) q.push({node->right, hd + 1});
    }

    for (auto& entry : view) cout << entry.second << " ";
}

bool isLeaf(Node* node) {
    return node->left == nullptr && node->right == nullptr;
}

void addLeaves(Node* root, vector<int>& result) {
    if (root == nullptr) return;
    if (isLeaf(root)) {
        result.push_back(root->data);
        return;
    }
    addLeaves(root->left, result);
    addLeaves(root->right, result);
}

// Anticlockwise boundary: root, left boundary, leaves, then right boundary from bottom to top
vector<int> boundaryTraversal(Node* root) {
    vector<int> result;
    if (root == nullptr) return result;
    if (!isLeaf(root)) result.push_back(root->data);

    for (Node* curr = root->left; curr; curr = curr->left ? curr->left : curr->right) {
        if (!isLeaf(curr)) result.push_back(curr->data);
    }

    addLeaves(root, result);

    vector<int> rightPart;
    for (Node* curr = root->right; curr; curr = curr->right ? curr->right : curr->left) {
        if (!isLeaf(curr)) rightPart.push_back(curr->data);
    }
    result.insert(result.end(), rightPart.rbegin(), rightPart.rend());
    return result;
}

// Fills path with the nodes from the root to key; returns false if key is not in the tree
bool rootToNodePath(Node* root, int key, vector<int>& path) {
    if (root == nullptr) return false;

    path.push_back(root->data);
    if (root->data == key) return true;
    if (rootToNodePath(root->left, key, path) || rootToNodePath(root->right, key, path)) return true;

    path.pop_back();
    return false;
}

// Every node has 0 or 2 children
bool isFullTree(Node* root) {
    if (root == nullptr) return true;
    if ((root->left == nullptr) != (root->right == nullptr)) return false;
    return isFullTree(root->left) && isFullTree(root->right);
}

// All levels are filled except possibly the last, which is filled from the left
bool isCompleteTree(Node* root) {
    if (root == nullptr) return true;

    queue<Node*> q;
    q.push(root);
    bool missingSeen = false;

    while (!q.empty()) {
        Node* temp = q.front();
        q.pop();

        for (Node* child : {temp->left, temp->right}) {
            if (child) {
                if (missingSeen) return false;
                q.push(child);
            } else {
                missingSeen = true;
            }
        }
    }
    return true;
}

// All internal nodes have two children and all leaves are at the same level
bool isPerfectTree(Node* root, int depth, int level = 0) {
    if (root == nullptr) return true;

    if (root->left == nullptr && root->right == nullptr) {
        return depth == level + 1;
    }
    if (root->left == nullptr || root->right == nullptr) {
        return false;
    }
    return isPerfectTree(root->left, depth, level + 1) && isPerfectTree(root->right, depth, level + 1);
}

bool isPerfect(Node* root) {
    int depth = 0;
    for (Node* temp = root; temp; temp = temp->left) depth++;
    return isPerfectTree(root, depth);
}

// Checks the BST property using the allowed (min, max) range of each node
bool isValidBST(Node* root, long long minVal = LLONG_MIN, long long maxVal = LLONG_MAX) {
    if (root == nullptr) return true;
    if (root->data <= minVal || root->data >= maxVal) return false;
    return isValidBST(root->left, minVal, root->data) && isValidBST(root->right, root->data, maxVal);
}

// Goes left or right by comparing with the key: O(h)
bool searchBST(Node* root, int key) {
    while (root && root->data != key) {
        root = (key < root->data) ? root->left : root->right;
    }
    return root != nullptr;
}

// The minimum of a BST is its leftmost node, the maximum its rightmost node
int minBST(Node* root) {
    while (root->left) root = root->left;
    return root->data;
}

int maxBST(Node* root) {
    while (root->right) root = root->right;
    return root->data;
}

// Inserts a key into a BST iteratively
Node* insertBST(Node* root, int key) {
    if (root == nullptr) return new Node(key);

    Node* curr = root;
    while (true) {
        if (key >= curr->data) {
            if (curr->right) {
                curr = curr->right;
            } else {
                curr->right = new Node(key);
                break;
            }
        } else {
            if (curr->left) {
                curr = curr->left;
            } else {
                curr->left = new Node(key);
                break;
            }
        }
    }
    return root;
}

// Removes a node by attaching its right subtree to the rightmost node of its left subtree
Node* joinChildren(Node* node) {
    Node* result;
    if (node->left == nullptr) {
        result = node->right;
    } else if (node->right == nullptr) {
        result = node->left;
    } else {
        Node* lastRight = node->left;
        while (lastRight->right) lastRight = lastRight->right;
        lastRight->right = node->right;
        result = node->left;
    }
    delete node;
    return result;
}

// Deletes a key from a BST iteratively
Node* deleteBST(Node* root, int key) {
    if (root == nullptr) return nullptr;
    if (root->data == key) return joinChildren(root);

    Node* curr = root;
    while (curr != nullptr) {
        if (key < curr->data) {
            if (curr->left && curr->left->data == key) {
                curr->left = joinChildren(curr->left);
                break;
            }
            curr = curr->left;
        } else {
            if (curr->right && curr->right->data == key) {
                curr->right = joinChildren(curr->right);
                break;
            }
            curr = curr->right;
        }
    }
    return root;
}

// Finds the kth largest value in a BST using reverse inorder (Right, Node, Left)
void kthLargestHelper(Node* root, int k, int& count, int& result) {
    if (root == nullptr || count >= k) return;

    kthLargestHelper(root->right, k, count, result);
    if (++count == k) {
        result = root->data;
        return;
    }
    kthLargestHelper(root->left, k, count, result);
}

int kthLargest(Node* root, int k) {
    int count = 0;
    int result = -1;
    kthLargestHelper(root, k, count, result);
    return result;
}

void destroyTree(Node* root) {
    if (root == nullptr) return;
    destroyTree(root->left);
    destroyTree(root->right);
    delete root;
}

int main() {
    Node* root = convertArrToBT({10, 5, 15, 2, 6, 12, 16});

    cout << "Level order:\n";
    levelOrder(root);

    cout << "Inorder: ";
    inorder(root);
    cout << "\nInorder (iterative): ";
    inorderIterative(root);
    cout << "\nPreorder: ";
    preorder(root);
    cout << "\nPreorder (iterative): ";
    preorderIterative(root);
    cout << "\nPostorder: ";
    postorder(root);
    cout << "\nPostorder (iterative): ";
    postorderIterative(root);
    cout << endl;

    cout << "Morris inorder: ";
    morrisInorder(root);
    cout << endl;

    cout << "Left view: ";
    leftView(root);
    cout << "\nTop view: ";
    topAndBottomView(root, true);
    cout << "\nBottom view: ";
    topAndBottomView(root, false);
    cout << "\nBoundary: ";
    for (int x : boundaryTraversal(root)) cout << x << " ";
    cout << endl;

    vector<int> path;
    rootToNodePath(root, 6, path);
    cout << "Path to 6: ";
    for (int x : path) cout << x << " ";
    cout << endl;

    cout << "Nodes: " << countNodes(root) << ", sum: " << sumOfNodes(root) << endl;
    cout << "Max: " << findMax(root) << ", min: " << findMin(root) << endl;
    cout << "Contains 12? " << (search(root, 12) ? "Yes" : "No") << endl;
    cout << "BST search 13? " << (searchBST(root, 13) ? "Yes" : "No") << endl;
    cout << "BST min: " << minBST(root) << ", BST max: " << maxBST(root) << endl;

    mirror(root);
    cout << "Mirror (level order):\n";
    levelOrder(root);
    mirror(root);

    cout << "Leaf nodes: " << countLeafNodes(root) << endl;
    cout << "Max depth: " << maxDepth(root) << " (iterative: " << maxDepthIterative(root) << ")" << endl;
    cout << "Full? " << (isFullTree(root) ? "Yes" : "No") << endl;
    cout << "Complete? " << (isCompleteTree(root) ? "Yes" : "No") << endl;
    cout << "Perfect? " << (isPerfect(root) ? "Yes" : "No") << endl;
    cout << "Valid BST? " << (isValidBST(root) ? "Yes" : "No") << endl;

    root = insertBST(root, 7);
    root = deleteBST(root, 5);
    cout << "Inorder after inserting 7 and deleting 5: ";
    inorder(root);
    cout << endl;

    cout << "2nd largest: " << kthLargest(root, 2) << endl;

    destroyTree(root);
    return 0;
}
