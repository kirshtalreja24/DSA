#include <iostream>
#include <algorithm>
using namespace std;

// Array-based heap (0-based) that can be used as a max heap or a min heap
class Heap {
    int* arr;
    int size;
    int capacity;

public:
    Heap(int cap = 100) {
        capacity = cap;
        arr = new int[capacity];
        size = 0;
    }

    ~Heap() {
        delete[] arr;
    }

    // Pushes arr[index] down until its subtree is a max heap
    void maxHeapify(int index) {
        int largest = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;

        if (left < size && arr[left] > arr[largest]) largest = left;
        if (right < size && arr[right] > arr[largest]) largest = right;

        if (largest != index) {
            swap(arr[index], arr[largest]);
            maxHeapify(largest);
        }
    }

    void insertMax(int value) {
        if (size == capacity) return;

        int index = size;
        arr[size++] = value;

        while (index > 0) {
            int parent = (index - 1) / 2;
            if (arr[parent] >= arr[index]) break;
            swap(arr[parent], arr[index]);
            index = parent;
        }
    }

    void deleteMax() {
        if (size == 0) return;

        arr[0] = arr[--size];
        maxHeapify(0);
    }

    // Removes the first occurrence of value from a max heap
    void deleteValueMax(int value) {
        int i = find(value);
        if (i == -1) return;

        arr[i] = arr[--size];
        maxHeapify(i);
        while (i > 0 && arr[(i - 1) / 2] < arr[i]) {
            swap(arr[(i - 1) / 2], arr[i]);
            i = (i - 1) / 2;
        }
    }

    // Pushes arr[index] down until its subtree is a min heap
    void minHeapify(int index) {
        int smallest = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;

        if (left < size && arr[left] < arr[smallest]) smallest = left;
        if (right < size && arr[right] < arr[smallest]) smallest = right;

        if (smallest != index) {
            swap(arr[index], arr[smallest]);
            minHeapify(smallest);
        }
    }

    void insertMin(int value) {
        if (size == capacity) return;

        int index = size;
        arr[size++] = value;

        while (index > 0) {
            int parent = (index - 1) / 2;
            if (arr[parent] <= arr[index]) break;
            swap(arr[parent], arr[index]);
            index = parent;
        }
    }

    void deleteMin() {
        if (size == 0) return;

        arr[0] = arr[--size];
        minHeapify(0);
    }

    // Removes the first occurrence of value from a min heap
    void deleteValueMin(int value) {
        int i = find(value);
        if (i == -1) return;

        arr[i] = arr[--size];
        minHeapify(i);
        while (i > 0 && arr[(i - 1) / 2] > arr[i]) {
            swap(arr[(i - 1) / 2], arr[i]);
            i = (i - 1) / 2;
        }
    }

    int find(int value) {
        for (int i = 0; i < size; i++) {
            if (arr[i] == value) return i;
        }
        return -1;
    }

    void print() {
        for (int i = 0; i < size; i++) {
            cout << arr[i] << " ";
        }
        cout << endl;
    }
};

// Pushes arr[index] down within the first n elements (max heap, 0-based)
void heapifyForSort(int arr[], int n, int index) {
    int largest = index;
    int left = 2 * index + 1;
    int right = 2 * index + 2;

    if (left < n && arr[left] > arr[largest]) largest = left;
    if (right < n && arr[right] > arr[largest]) largest = right;

    if (largest != index) {
        swap(arr[index], arr[largest]);
        heapifyForSort(arr, n, largest);
    }
}

// Sorts in ascending order: build a max heap, then move the max to the end each step
void heapSort(int arr[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapifyForSort(arr, n, i);
    }

    for (int i = n - 1; i > 0; i--) {
        swap(arr[0], arr[i]);
        heapifyForSort(arr, i, 0);
    }
}

int main() {
    int data[] = {25, 30, 35, 11, 15, 19, 18, 55, 78, 36};
    int n = 10;

    Heap maxHeap;
    for (int x : data) maxHeap.insertMax(x);
    cout << "Max heap: ";
    maxHeap.print();

    maxHeap.deleteMax();
    cout << "After deleting max: ";
    maxHeap.print();

    maxHeap.deleteValueMax(55);
    cout << "After deleting 55: ";
    maxHeap.print();

    Heap minHeap;
    for (int x : data) minHeap.insertMin(x);
    cout << "\nMin heap: ";
    minHeap.print();

    minHeap.deleteMin();
    cout << "After deleting min: ";
    minHeap.print();

    minHeap.deleteValueMin(18);
    cout << "After deleting 18: ";
    minHeap.print();

    heapSort(data, n);
    cout << "\nHeap sort: ";
    for (int x : data) cout << x << " ";
    cout << endl;

    return 0;
}
