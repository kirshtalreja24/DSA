#include <iostream>
#include <climits>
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

bool isBST(Node* root, long long minVal, long long maxVal) {
    if (root == nullptr)
        return true;

    if (root->data <= minVal || root->data >= maxVal)
        return false;

    return isBST(root->left, minVal, root->data) &&
           isBST(root->right, root->data, maxVal);
}

Node* inorderSuccessor(Node* root, int key) {
    Node* successor = nullptr;

    while (root != nullptr) {
        if (key < root->data) {
            successor = root;
            root = root->left;
        }
        else {
            root = root->right;
        }
    }

    return successor;
}

void kthSmallestHelper(Node* root, int k,
                       int& count, Node*& answer) {
    if (root == nullptr || answer != nullptr)
        return;

    kthSmallestHelper(root->left, k, count, answer);

    if (answer != nullptr)
        return;

    count++;

    if (count == k) {
        answer = root;
        return;
    }

    kthSmallestHelper(root->right, k, count, answer);
}

Node* kthSmallest(Node* root, int k) {
    if (k <= 0)
        return nullptr;

    int count = 0;
    Node* answer = nullptr;

    kthSmallestHelper(root, k, count, answer);

    return answer;
}

void displayKth(Node* root, int k) {
    Node* result = kthSmallest(root, k);

    cout << k;

    if (k % 100 >= 11 && k % 100 <= 13)
        cout << "th";
    else if (k % 10 == 1)
        cout << "st";
    else if (k % 10 == 2)
        cout << "nd";
    else if (k % 10 == 3)
        cout << "rd";
    else
        cout << "th";

    cout << " smallest = ";

    if (result != nullptr)
        cout << result->data;
    else
        cout << "Out of range";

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
    Node* A = new Node(50);

    A->left = new Node(30);
    A->right = new Node(70);
    A->left->left = new Node(20);
    A->left->right = new Node(40);
    A->right->left = new Node(60);
    A->right->right = new Node(80);

    Node* B = new Node(50);

    B->left = new Node(30);
    B->right = new Node(70);
    B->left->left = new Node(20);
    B->left->right = new Node(60);
    B->right->left = new Node(40);
    B->right->right = new Node(80);

    bool validA = isBST(A, LLONG_MIN, LLONG_MAX);
    bool validB = isBST(B, LLONG_MIN, LLONG_MAX);

    cout << "Tree A : "
         << (validA ? "VALID BST" : "CORRUPTED") << endl;

    cout << "Tree B : "
         << (validB ? "VALID BST" : "CORRUPTED") << endl;

    if (validA) {
        int keys[] = {40, 60, 30, 80};

        for (int key : keys) {
            Node* result = inorderSuccessor(A, key);

            cout << "Successor(" << key << ") = ";

            if (result != nullptr)
                cout << result->data;
            else
                cout << "None";

            cout << endl;
        }

        displayKth(A, 3);
        displayKth(A, 7);
        displayKth(A, 8);
    }

    if (!validB)
        cout << "Tree B lookups skipped because it is not a valid BST."
             << endl;

    destroyTree(A);
    destroyTree(B);

    return 0;
}
