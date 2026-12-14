#include <iostream>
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

Node* insert(Node* root, int id) {
    if (root == nullptr)
        return new Node(id);

    if (id < root->data)
        root->left = insert(root->left, id);
    else if (id > root->data)
        root->right = insert(root->right, id);

    return root;
}

Node* findMin(Node* root) {
    if (root == nullptr)
        return nullptr;

    while (root->left != nullptr)
        root = root->left;

    return root;
}

Node* findMax(Node* root) {
    if (root == nullptr)
        return nullptr;

    while (root->right != nullptr)
        root = root->right;

    return root;
}

bool search(Node* root, int id) {
    while (root != nullptr) {
        if (id == root->data)
            return true;
        else if (id < root->data)
            root = root->left;
        else
            root = root->right;
    }

    return false;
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

// Removes the node that was copied up as successor/predecessor (it has at most one child)
Node* removeReplacedNode(Node* root, int id) {
    if (root == nullptr)
        return nullptr;

    if (id < root->data)
        root->left = removeReplacedNode(root->left, id);
    else if (id > root->data)
        root->right = removeReplacedNode(root->right, id);
    else {
        if (root->left == nullptr) {
            Node* temp = root->right;
            delete root;
            return temp;
        }

        if (root->right == nullptr) {
            Node* temp = root->left;
            delete root;
            return temp;
        }
    }

    return root;
}

// Deletes a node, replacing a node with two children by its inorder successor
Node* deleteNode(Node* root, int id) {
    if (root == nullptr)
        return nullptr;

    if (id < root->data)
        root->left = deleteNode(root->left, id);
    else if (id > root->data)
        root->right = deleteNode(root->right, id);
    else {
        if (root->left == nullptr && root->right == nullptr) {
            cout << "Discharge " << id << " -> LEAF" << endl;
            delete root;
            return nullptr;
        }

        if (root->left == nullptr || root->right == nullptr) {
            cout << "Discharge " << id << " -> ONE CHILD" << endl;

            Node* child = (root->left != nullptr)
                          ? root->left : root->right;

            delete root;
            return child;
        }

        Node* successor = findMin(root->right);

        cout << "Discharge " << id
             << " -> TWO CHILDREN (replaced by successor "
             << successor->data << ")" << endl;

        root->data = successor->data;
        root->right = removeReplacedNode(root->right, successor->data);
    }

    return root;
}

// Deletes a node, replacing a node with two children by its inorder predecessor
Node* deleteUsingPredecessor(Node* root, int id) {
    if (root == nullptr)
        return nullptr;

    if (id < root->data)
        root->left = deleteUsingPredecessor(root->left, id);
    else if (id > root->data)
        root->right = deleteUsingPredecessor(root->right, id);
    else {
        if (root->left == nullptr && root->right == nullptr) {
            cout << "Discharge " << id << " -> LEAF" << endl;
            delete root;
            return nullptr;
        }

        if (root->left == nullptr || root->right == nullptr) {
            cout << "Discharge " << id << " -> ONE CHILD" << endl;

            Node* child = (root->left != nullptr)
                          ? root->left : root->right;

            delete root;
            return child;
        }

        Node* predecessor = findMax(root->left);

        cout << "Discharge " << id
             << " -> TWO CHILDREN (replaced by predecessor "
             << predecessor->data << ")" << endl;

        root->data = predecessor->data;
        root->left = removeReplacedNode(root->left, predecessor->data);
    }

    return root;
}

void display(Node* root) {
    cout << "pre-order : ";
    preorder(root);

    cout << "\nin-order : ";
    inorder(root);

    cout << endl;
}

void discharge(Node*& root, int id) {
    if (!search(root, id)) {
        cout << "Discharge " << id << " -> Patient not found" << endl;
        return;
    }

    root = deleteNode(root, id);
    display(root);
}

void destroyTree(Node* root) {
    if (root == nullptr)
        return;

    destroyTree(root->left);
    destroyTree(root->right);
    delete root;
}

int main() {
    Node* root = nullptr;

    int patients[] = {
        10, 6, 13, 4, 8, 11, 25,
        2, 5, 7, 9, 12, 20
    };

    for (int id : patients)
        root = insert(root, id);

    cout << "Initial pre-order : ";
    preorder(root);
    cout << endl;

    int discharges[] = {2, 11, 6, 99};

    for (int id : discharges)
        discharge(root, id);

    Node* bonusRoot = nullptr;

    for (int id : patients)
        bonusRoot = insert(bonusRoot, id);

    cout << "\n--- BONUS: Predecessor Deletion ---\n";

    for (int id : discharges) {
        if (!search(bonusRoot, id)) {
            cout << "Discharge " << id << " -> Patient not found" << endl;
            continue;
        }

        bonusRoot = deleteUsingPredecessor(bonusRoot, id);
        display(bonusRoot);
    }

    destroyTree(root);
    destroyTree(bonusRoot);

    return 0;
}
