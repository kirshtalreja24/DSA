#include <iostream>
#include <vector>
using namespace std;

struct Folder {
    vector<int> files;
    vector<Folder*> subfolders;
};

// Returns the total size of all files in a folder and its subfolders
int getFolderSize(const Folder& folder) {
    int sum = 0;
    for (int size : folder.files) {
        sum += size;
    }
    for (Folder* sub : folder.subfolders) {
        sum += getFolderSize(*sub);
    }
    return sum;
}

int main() {
    Folder sub1;
    sub1.files = {5};

    Folder sub2;
    sub2.files = {15};

    Folder root;
    root.files = {10, 20};
    root.subfolders = {&sub1, &sub2};

    cout << "Total folder size: " << getFolderSize(root) << endl;

    return 0;
}
