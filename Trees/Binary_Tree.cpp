#include <iostream>
#include <vector>
#include <stack>
#include <queue>
#include <climits>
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
