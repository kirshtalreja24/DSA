#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Selection sort: moves the minimum of the unsorted part to the front each pass
void selectionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        swap(arr[minIndex], arr[i]);
    }
}

// Bubble sort: stops early when a pass makes no swaps
void bubbleSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

// Insertion sort: inserts each element into the sorted part on its left
void insertionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// Merges the sorted halves arr[low..mid] and arr[mid+1..high]
void merge(vector<int>& arr, int low, int mid, int high) {
    vector<int> temp;
    int left = low;
    int right = mid + 1;

    while (left <= mid && right <= high) {
        if (arr[left] <= arr[right]) {
            temp.push_back(arr[left++]);
        } else {
            temp.push_back(arr[right++]);
        }
    }
    while (left <= mid) temp.push_back(arr[left++]);
    while (right <= high) temp.push_back(arr[right++]);

    for (int i = low; i <= high; i++) {
        arr[i] = temp[i - low];
    }
}

// Merge sort
void mergeSort(vector<int>& arr, int low, int high) {
    if (low >= high) return;

    int mid = low + (high - low) / 2;
    mergeSort(arr, low, mid);
    mergeSort(arr, mid + 1, high);
    merge(arr, low, mid, high);
}

// Places the pivot (first element) at its sorted position and returns that index
int partition(vector<int>& arr, int low, int high) {
    int pivot = arr[low];
    int i = low;
    int j = high;

    while (i < j) {
        while (arr[i] <= pivot && i < high) i++;
        while (arr[j] > pivot && j > low) j--;
        if (i < j) swap(arr[i], arr[j]);
    }
    swap(arr[low], arr[j]);
    return j;
}

// Quick sort
void quickSort(vector<int>& arr, int low, int high) {
    if (low < high) {
        int pivotIndex = partition(arr, low, high);
        quickSort(arr, low, pivotIndex - 1);
        quickSort(arr, pivotIndex + 1, high);
    }
}

// Shell sort: insertion sort on elements gap apart, halving the gap each pass
void shellSort(vector<int>& arr) {
    int n = arr.size();
    for (int gap = n / 2; gap >= 1; gap /= 2) {
        for (int i = gap; i < n; i++) {
            for (int j = i - gap; j >= 0 && arr[j] > arr[j + gap]; j -= gap) {
                swap(arr[j], arr[j + gap]);
            }
        }
    }
}

// Counting sort for non-negative integers
void countSort(vector<int>& arr) {
    if (arr.empty()) return;

    int maxVal = *max_element(arr.begin(), arr.end());
    vector<int> count(maxVal + 1, 0);

    for (int x : arr) count[x]++;
    for (int i = 1; i <= maxVal; i++) count[i] += count[i - 1];

    vector<int> result(arr.size());
    for (int i = arr.size() - 1; i >= 0; i--) {
        result[--count[arr[i]]] = arr[i];
    }
    arr = result;
}

// Stable counting sort on the digit at place value pos
void countSortByDigit(vector<int>& arr, int pos) {
    int count[10] = {0};
    for (int x : arr) count[(x / pos) % 10]++;
    for (int i = 1; i < 10; i++) count[i] += count[i - 1];

    vector<int> result(arr.size());
    for (int i = arr.size() - 1; i >= 0; i--) {
        int digit = (arr[i] / pos) % 10;
        result[--count[digit]] = arr[i];
    }
    arr = result;
}

// Radix sort for non-negative integers
void radixSort(vector<int>& arr) {
    if (arr.empty()) return;

    int maxVal = *max_element(arr.begin(), arr.end());
    for (int pos = 1; maxVal / pos > 0; pos *= 10) {
        countSortByDigit(arr, pos);
    }
}

void printArray(const string& name, const vector<int>& arr) {
    cout << name << ": ";
    for (int x : arr) cout << x << " ";
    cout << endl;
}

int main() {
    const vector<int> input = {8, 2, 7, 5, 6, 7, 1, 9};

    vector<int> arr = input;
    selectionSort(arr);
    printArray("Selection sort", arr);

    arr = input;
    bubbleSort(arr);
    printArray("Bubble sort   ", arr);

    arr = input;
    insertionSort(arr);
    printArray("Insertion sort", arr);

    arr = input;
    mergeSort(arr, 0, arr.size() - 1);
    printArray("Merge sort    ", arr);

    arr = input;
    quickSort(arr, 0, arr.size() - 1);
    printArray("Quick sort    ", arr);

    arr = input;
    shellSort(arr);
    printArray("Shell sort    ", arr);

    arr = input;
    countSort(arr);
    printArray("Count sort    ", arr);

    arr = {170, 45, 75, 90, 802, 24, 2, 66};
    radixSort(arr);
    printArray("Radix sort    ", arr);

    return 0;
}
