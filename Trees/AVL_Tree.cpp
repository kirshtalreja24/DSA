#include <iostream>
#include <algorithm>
using namespace std;

class Node {
public:
    int data;
    Node* left;
    Node* right;
    int height;

    Node(int val) {
        data = val;
        left = nullptr;
        right = nullptr;
        height = 1;
    }
};

int getHeight(Node* root) {
    return root ? root->height : 0;
}

int getBalance(Node* root) {
    return root ? getHeight(root->left) - getHeight(root->right) : 0;
}

void updateHeight(Node* root) {
    root->height = 1 + max(getHeight(root->left), getHeight(root->right));
}

Node* leftRotation(Node* root) {
    Node* child = root->right;
    Node* childLeft = child->left;

    child->left = root;
    root->right = childLeft;

    updateHeight(root);
    updateHeight(child);
    return child;
}

Node* rightRotation(Node* root) {
    Node* child = root->left;
    Node* childRight = child->right;

    child->right = root;
    root->left = childRight;

    updateHeight(root);
    updateHeight(child);
    return child;
}

// Fixes an unbalanced node with the right rotation (LL, RR, LR, RL cases)
Node* rebalance(Node* root) {
    updateHeight(root);
    int balance = getBalance(root);

    if (balance > 1) {
        if (getBalance(root->left) < 0) {
            root->left = leftRotation(root->left);
        }
        return rightRotation(root);
    }

    if (balance < -1) {
        if (getBalance(root->right) > 0) {
            root->right = rightRotation(root->right);
        }
        return leftRotation(root);
    }

    return root;
}

// Inserts a key (duplicates are ignored) and rebalances on the way back up
Node* insert(Node* root, int key) {
    if (root == nullptr) return new Node(key);

    if (key < root->data) {
        root->left = insert(root->left, key);
    } else if (key > root->data) {
        root->right = insert(root->right, key);
    } else {
        return root;
    }

    return rebalance(root);
}

// Deletes a key and rebalances on the way back up
Node* deleteNode(Node* root, int key) {
    if (root == nullptr) return nullptr;

    if (key < root->data) {
        root->left = deleteNode(root->left, key);
    } else if (key > root->data) {
        root->right = deleteNode(root->right, key);
    } else {
        if (root->left == nullptr || root->right == nullptr) {
            Node* child = root->left ? root->left : root->right;
            delete root;
            return child;
        }

        Node* successor = root->right;
        while (successor->left) {
            successor = successor->left;
        }
        root->data = successor->data;
        root->right = deleteNode(root->right, successor->data);
    }

    return rebalance(root);
}

// Standard BST search, O(log n) because the tree stays balanced
bool search(Node* root, int key) {
    while (root && root->data != key) {
        root = (key < root->data) ? root->left : root->right;
    }
    return root != nullptr;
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
    Node* root = nullptr;

    for (int key : {10, 20, 30, 50, 70, 5, 100, 95}) {
        root = insert(root, key);
    }

    cout << "Preorder: ";
    preorder(root);
    cout << endl;

    cout << "Inorder: ";
    inorder(root);
    cout << "\nHeight: " << getHeight(root) << endl;
    cout << "Search 70: " << (search(root, 70) ? "found" : "not found") << endl;

    root = deleteNode(root, 100);
    cout << "After deleting 100: ";
    preorder(root);
    cout << endl;

    root = deleteNode(root, 50);
    cout << "After deleting 50: ";
    preorder(root);
    cout << endl;

    destroyTree(root);
    return 0;
}
