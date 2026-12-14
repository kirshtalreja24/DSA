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

Node* insert(Node* root, int rollNo) {
    if (root == nullptr)
        return new Node(rollNo);

    if (rollNo < root->data)
        root->left = insert(root->left, rollNo);
    else if (rollNo > root->data)
        root->right = insert(root->right, rollNo);
    else
        cout << "Duplicate roll number " << rollNo << " ignored" << endl;

    return root;
}

bool search(Node* root, int rollNo, bool& first) {
    if (root == nullptr) {
        cout << "NOT FOUND" << endl;
        return false;
    }

    if (!first)
        cout << " -> ";

    cout << root->data;
    first = false;

    if (rollNo == root->data) {
        cout << " FOUND" << endl;
        return true;
    }

    if (rollNo < root->data)
        return search(root->left, rollNo, first);

    return search(root->right, rollNo, first);
}

void inorder(Node* root) {
    if (root == nullptr)
        return;

    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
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
    int choice, rollNo;

    do {
        cout << "\n1. Register applicant\n";
        cout << "2. Search applicant\n";
        cout << "3. Display sorted list\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        if (!(cin >> choice)) break;

        switch (choice) {
            case 1:
                cout << "Enter roll number: ";
                cin >> rollNo;
                root = insert(root, rollNo);
                break;

            case 2: {
                cout << "Enter roll number: ";
                cin >> rollNo;
                cout << "Search " << rollNo << " : ";
                bool first = true;
                search(root, rollNo, first);
                break;
            }

            case 3:
                cout << "Sorted list : ";
                inorder(root);
                cout << endl;
                break;

            case 4:
                cout << "Exiting portal." << endl;
                break;

            default:
                cout << "Invalid choice!" << endl;
        }

    } while (choice != 4);

    destroyTree(root);
    return 0;
}
