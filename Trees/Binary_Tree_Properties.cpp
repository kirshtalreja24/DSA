#include <iostream>
#include <queue>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int value) {
        data = value;
        left = right = nullptr;
    }
};

Node* createNode(int value) {
    return new Node(value);
}

void preorder(Node* root) {
    if (root == nullptr)
        return;

    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}

void inorder(Node* root) {
    if (root == nullptr)
        return;

    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

void postorder(Node* root) {
    if (root == nullptr)
        return;

    postorder(root->left);
    postorder(root->right);
    cout << root->data << " ";
}

void levelorder(Node* root) {
    if (root == nullptr)
        return;

    queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        Node* current = q.front();
        q.pop();

        cout << current->data << " ";

        if (current->left != nullptr)
            q.push(current->left);

        if (current->right != nullptr)
            q.push(current->right);
    }
}

int countNodes(Node* root) {
    if (root == nullptr)
        return 0;

    return 1 + countNodes(root->left)
             + countNodes(root->right);
}

int countLeaves(Node* root) {
    if (root == nullptr)
        return 0;

    if (root->left == nullptr && root->right == nullptr)
        return 1;

    return countLeaves(root->left)
         + countLeaves(root->right);
}

int height(Node* root) {
    if (root == nullptr)
        return -1;

    int leftHeight = height(root->left);
    int rightHeight = height(root->right);

    if (leftHeight > rightHeight)
        return 1 + leftHeight;

    return 1 + rightHeight;
}

bool isFull(Node* root) {
    if (root == nullptr)
        return true;

    if (root->left == nullptr && root->right == nullptr)
        return true;

    if (root->left != nullptr && root->right != nullptr)
        return isFull(root->left) && isFull(root->right);

    return false;
}

bool isComplete(Node* root) {
    if (root == nullptr)
        return true;

    queue<Node*> q;
    q.push(root);

    bool missingChildSeen = false;

    while (!q.empty()) {
        Node* current = q.front();
        q.pop();

        if (current->left != nullptr) {
            if (missingChildSeen)
                return false;

            q.push(current->left);
        }
        else {
            missingChildSeen = true;
        }

        if (current->right != nullptr) {
            if (missingChildSeen)
                return false;

            q.push(current->right);
        }
        else {
            missingChildSeen = true;
        }
    }

    return true;
}

void analyzeChart(string name, Node* root) {
    cout << "\n========== " << name << " ==========\n";

    cout << "Pre-order : ";
    preorder(root);

    cout << "\nIn-order : ";
    inorder(root);

    cout << "\nPost-order : ";
    postorder(root);

    cout << "\nLevel-order : ";
    levelorder(root);

    cout << "\nNodes : " << countNodes(root);
    cout << "\nLeaves : " << countLeaves(root);
    cout << "\nHeight : " << height(root);

    cout << "\nFull? : ";
    cout << (isFull(root) ? "Yes" : "No");

    cout << "\nComplete? : ";
    cout << (isComplete(root) ? "Yes" : "No");

    cout << endl;
}

void destroyTree(Node* root) {
    if (root == nullptr)
        return;

    destroyTree(root->left);
    destroyTree(root->right);
    delete root;
}

int main() {
    Node* A = createNode(1);

    A->left = createNode(2);
    A->right = createNode(3);
    A->left->left = createNode(4);
    A->left->right = createNode(5);
    A->right->left = createNode(6);

    Node* B = createNode(1);

    B->left = createNode(2);
    B->right = createNode(3);
    B->left->left = createNode(4);
    B->left->right = createNode(5);
    B->right->right = createNode(7);

    Node* C = createNode(1);

    C->left = createNode(2);
    C->right = createNode(3);
    C->left->left = createNode(4);
    C->left->right = createNode(5);
    C->right->left = createNode(6);
    C->right->right = createNode(7);

    analyzeChart("Chart A", A);
    analyzeChart("Chart B", B);
    analyzeChart("Chart C", C);

    destroyTree(A);
    destroyTree(B);
    destroyTree(C);

    return 0;
}
