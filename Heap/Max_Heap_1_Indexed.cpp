#include <iostream>
#include <algorithm>
using namespace std;

/*
    1-based indexing:  left = 2i,     right = 2i + 1,  parent = i / 2
    0-based indexing:  left = 2i + 1, right = 2i + 2,  parent = (i - 1) / 2
*/

class Heap {
    int arr[100];
    int size;

public:
    Heap() {
        size = 0;
    }

    // Adds the value at the end and moves it up while it is larger than its parent
    void insert(int val) {
        size++;
        int index = size;
        arr[index] = val;

        while (index > 1) {
            int parent = index / 2;
            if (arr[parent] < arr[index]) {
                swap(arr[parent], arr[index]);
                index = parent;
            } else {
                return;
            }
        }
    }

    // Removes the root: moves the last element to the root and pushes it down
    void deleteRoot() {
        if (size == 0) return;

        arr[1] = arr[size];
        size--;

        int i = 1;
        while (true) {
            int largest = i;
            int left = 2 * i;
            int right = 2 * i + 1;

            if (left <= size && arr[left] > arr[largest]) largest = left;
            if (right <= size && arr[right] > arr[largest]) largest = right;

            if (largest == i) return;
            swap(arr[i], arr[largest]);
            i = largest;
        }
    }

    void print() {
        for (int i = 1; i <= size; i++) {
            cout << arr[i] << " ";
        }
        cout << endl;
    }
};

// Pushes arr[i] down until the subtree rooted at i is a max heap (1-based, n elements)
void heapify(int arr[], int n, int i) {
    int largest = i;
    int left = 2 * i;
    int right = 2 * i + 1;

    if (left <= n && arr[largest] < arr[left]) largest = left;
    if (right <= n && arr[largest] < arr[right]) largest = right;

    if (largest != i) {
        swap(arr[i], arr[largest]);
        heapify(arr, n, largest);
    }
}

// Builds a max heap, then repeatedly moves the root to the end (1-based, n elements)
void heapSort(int arr[], int n) {
    for (int i = n / 2; i > 0; i--) {
        heapify(arr, n, i);
    }

    for (int size = n; size > 1; size--) {
        swap(arr[size], arr[1]);
        heapify(arr, size - 1, 1);
    }
}

int main() {
    Heap h;
    for (int x : {10, 11, 12, 15, 90, 100}) {
        h.insert(x);
    }
    cout << "Heap: ";
    h.print();

    h.deleteRoot();
    cout << "After deleting root: ";
    h.print();

    int arr[8] = {-1, 10, 20, 15, 12, 40, 25, 18};
    int n = 7;

    for (int i = n / 2; i > 0; i--) {
        heapify(arr, n, i);
    }
    cout << "Heapified array: ";
    for (int i = 1; i <= n; i++) cout << arr[i] << " ";
    cout << endl;

    heapSort(arr, n);
    cout << "Heap sorted: ";
    for (int i = 1; i <= n; i++) cout << arr[i] << " ";
    cout << endl;

    return 0;
}
