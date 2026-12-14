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

Node* insert(Node* root, int price) {
    if (root == nullptr)
        return new Node(price);

    if (price < root->data)
        root->left = insert(root->left, price);
    else if (price > root->data)
        root->right = insert(root->right, price);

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

int countNodes(Node* root) {
    if (root == nullptr)
        return 0;

    return 1 + countNodes(root->left)
             + countNodes(root->right);
}

void rangeSearch(Node* root, int low, int high,
                 int& visited, bool& first) {
    if (root == nullptr)
        return;

    visited++;

    if (root->data > low)
        rangeSearch(root->left, low, high, visited, first);

    if (root->data >= low && root->data <= high) {
        if (!first)
            cout << " ";

        cout << root->data;
        first = false;
    }

    if (root->data < high)
        rangeSearch(root->right, low, high, visited, first);
}

Node* floorPrice(Node* root, int x) {
    Node* answer = nullptr;

    while (root != nullptr) {
        if (root->data == x)
            return root;

        if (root->data < x) {
            answer = root;
            root = root->right;
        }
        else {
            root = root->left;
        }
    }

    return answer;
}

Node* ceilPrice(Node* root, int x) {
    Node* answer = nullptr;

    while (root != nullptr) {
        if (root->data == x)
            return root;

        if (root->data > x) {
            answer = root;
            root = root->left;
        }
        else {
            root = root->right;
        }
    }

    return answer;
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

    int prices[] = {
        1500, 800, 2500, 500, 1000,
        2000, 3500, 750, 1200, 3000
    };

    for (int price : prices)
        root = insert(root, price);

    int low = 1000;
    int high = 2500;

    int visited = 0;
    bool first = true;

    cout << "Range [" << low << ", " << high << "] : ";

    rangeSearch(root, low, high, visited, first);

    cout << "\nVisited nodes : " << visited;
    cout << "\nTotal nodes : " << countNodes(root) << endl;

    Node* cheapest = findMin(root);
    Node* expensive = findMax(root);

    cout << "Cheapest : ";

    if (cheapest != nullptr)
        cout << cheapest->data;
    else
        cout << "None";

    cout << "\nMost expensive : ";

    if (expensive != nullptr)
        cout << expensive->data;
    else
        cout << "None";

    cout << endl;

    Node* floor1800 = floorPrice(root, 1800);
    Node* ceil1800 = ceilPrice(root, 1800);

    cout << "Floor(1800) : ";

    if (floor1800 != nullptr)
        cout << floor1800->data;
    else
        cout << "None";

    cout << "  Ceil(1800) : ";

    if (ceil1800 != nullptr)
        cout << ceil1800->data;
    else
        cout << "None";

    cout << endl;

    Node* floor400 = floorPrice(root, 400);
    Node* ceil3600 = ceilPrice(root, 3600);

    cout << "Floor(400) : ";

    if (floor400 != nullptr)
        cout << floor400->data;
    else
        cout << "None";

    cout << "  Ceil(3600) : ";

    if (ceil3600 != nullptr)
        cout << ceil3600->data;
    else
        cout << "None";

    cout << endl;

    destroyTree(root);

    return 0;
}
