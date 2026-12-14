#include <iostream>
#include <vector>
#include <unordered_map>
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

// Builds the subtree for preorder[preStart..preEnd] and inorder[inStart..inEnd]
Node* buildFromPreIn(const vector<int>& preorder, int preStart, int preEnd,
                     int inStart, int inEnd, unordered_map<int, int>& inIndex) {
    if (preStart > preEnd || inStart > inEnd) return nullptr;

    Node* root = new Node(preorder[preStart]);
    int inRoot = inIndex[root->data];
    int leftCount = inRoot - inStart;

    root->left = buildFromPreIn(preorder, preStart + 1, preStart + leftCount, inStart, inRoot - 1, inIndex);
    root->right = buildFromPreIn(preorder, preStart + leftCount + 1, preEnd, inRoot + 1, inEnd, inIndex);
    return root;
}

// Constructs a binary tree from its preorder and inorder traversals
Node* buildTreeFromPreorderInorder(const vector<int>& preorder, const vector<int>& inorder) {
    unordered_map<int, int> inIndex;
    for (int i = 0; i < (int)inorder.size(); i++) {
        inIndex[inorder[i]] = i;
    }
    int n = preorder.size();
    return buildFromPreIn(preorder, 0, n - 1, 0, n - 1, inIndex);
}

// Builds the subtree for postorder[postStart..postEnd] and inorder[inStart..inEnd]
Node* buildFromPostIn(const vector<int>& postorder, int postStart, int postEnd,
                      int inStart, int inEnd, unordered_map<int, int>& inIndex) {
    if (postStart > postEnd || inStart > inEnd) return nullptr;

    Node* root = new Node(postorder[postEnd]);
    int inRoot = inIndex[root->data];
    int leftCount = inRoot - inStart;

    root->left = buildFromPostIn(postorder, postStart, postStart + leftCount - 1, inStart, inRoot - 1, inIndex);
    root->right = buildFromPostIn(postorder, postStart + leftCount, postEnd - 1, inRoot + 1, inEnd, inIndex);
    return root;
}

// Constructs a binary tree from its postorder and inorder traversals
Node* buildTreeFromPostorderInorder(const vector<int>& postorder, const vector<int>& inorder) {
    unordered_map<int, int> inIndex;
    for (int i = 0; i < (int)inorder.size(); i++) {
        inIndex[inorder[i]] = i;
    }
    int n = postorder.size();
    return buildFromPostIn(postorder, 0, n - 1, 0, n - 1, inIndex);
}

// Places preorder[i] only if it is below the upper bound allowed for this subtree
Node* buildBST(const vector<int>& preorder, int& i, int bound) {
    if (i == (int)preorder.size() || preorder[i] > bound) return nullptr;

    Node* root = new Node(preorder[i++]);
    root->left = buildBST(preorder, i, root->data);
    root->right = buildBST(preorder, i, bound);
    return root;
}

// Constructs a BST from its preorder traversal in O(n)
Node* bstFromPreorder(const vector<int>& preorder) {
    int i = 0;
    return buildBST(preorder, i, INT_MAX);
}

// Builds a height-balanced BST from arr[low..high], using the middle as root
Node* buildBalanced(const vector<int>& arr, int low, int high) {
    if (low > high) return nullptr;

    int mid = low + (high - low) / 2;
    Node* root = new Node(arr[mid]);
    root->left = buildBalanced(arr, low, mid - 1);
    root->right = buildBalanced(arr, mid + 1, high);
    return root;
}

// Constructs a balanced BST from a sorted array
Node* sortedArrayToBST(const vector<int>& arr) {
    return buildBalanced(arr, 0, arr.size() - 1);
}

int countNodes(Node* root) {
    if (root == nullptr) return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}

// Checks the complete-tree property using array indices (children of i are 2i+1 and 2i+2)
bool isCompleteTree(Node* root, int index, int nodeCount) {
    if (root == nullptr) return true;
    if (index >= nodeCount) return false;
    return isCompleteTree(root->left, 2 * index + 1, nodeCount) &&
           isCompleteTree(root->right, 2 * index + 2, nodeCount);
}

// Checks that every parent is greater than its children
bool isMaxOrder(Node* root) {
    if (root->left == nullptr && root->right == nullptr) return true;

    if (root->right == nullptr) {
        return root->data > root->left->data;
    }

    return root->data > root->left->data && root->data > root->right->data &&
           isMaxOrder(root->left) && isMaxOrder(root->right);
}

// A binary tree is a max heap if it is complete and follows the max order
bool isMaxHeap(Node* root) {
    if (root == nullptr) return true;
    return isCompleteTree(root, 0, countNodes(root)) && isMaxOrder(root);
}

void inorder(Node* root) {
    if (root == nullptr) return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

void preorder(Node* root) {
    if (root == nullptr) return;
    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}

void destroyTree(Node* root) {
    if (root == nullptr) return;
    destroyTree(root->left);
    destroyTree(root->right);
    delete root;
}

int main() {
    vector<int> pre = {3, 9, 20, 15, 7};
    vector<int> in = {9, 3, 15, 20, 7};
    vector<int> post = {9, 15, 7, 20, 3};

    Node* t1 = buildTreeFromPreorderInorder(pre, in);
    cout << "From preorder + inorder, preorder: ";
    preorder(t1);
    cout << endl;

    Node* t2 = buildTreeFromPostorderInorder(post, in);
    cout << "From postorder + inorder, preorder: ";
    preorder(t2);
    cout << endl;

    Node* t3 = bstFromPreorder({8, 5, 1, 7, 10, 12});
    cout << "BST from preorder, inorder: ";
    inorder(t3);
    cout << endl;

    Node* t4 = sortedArrayToBST({-10, -3, 0, 5, 9});
    cout << "BST from sorted array, preorder: ";
    preorder(t4);
    cout << endl;

    Node* heap = new Node(50);
    heap->left = new Node(30);
    heap->right = new Node(40);
    heap->left->left = new Node(10);
    cout << "Is max heap? " << (isMaxHeap(heap) ? "Yes" : "No") << endl;

    destroyTree(t1);
    destroyTree(t2);
    destroyTree(t3);
    destroyTree(t4);
    destroyTree(heap);
    return 0;
}
