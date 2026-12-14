#include <iostream>
#include <vector>
using namespace std;

// Returns the index of target in a sorted array, or -1 if not found
int binarySearch(const vector<int>& arr, int low, int high, int target) {
    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (arr[mid] == target) {
            return mid;
        } else if (arr[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

// Returns the first index whose value is >= element
int lowerBound(const vector<int>& arr, int element) {
    int low = 0, high = arr.size() - 1;
    int ans = arr.size();

    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] >= element) {
            ans = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    return ans;
}

// Returns the first index whose value is > element
int upperBound(const vector<int>& arr, int element) {
    int low = 0, high = arr.size() - 1;
    int ans = arr.size();

    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] > element) {
            ans = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    return ans;
}

// Returns the index of the smallest element in a rotated sorted array
int getPivot(const vector<int>& arr) {
    int start = 0;
    int end = arr.size() - 1;

    if (arr[start] <= arr[end]) return 0;

    while (start < end) {
        int mid = start + (end - start) / 2;
        if (arr[mid] >= arr[0]) {
            start = mid + 1;
        } else {
            end = mid;
        }
    }
    return start;
}

// Searches a rotated sorted array by finding the pivot first
int searchRotatedUsingPivot(const vector<int>& arr, int target) {
    int n = arr.size();
    int pivot = getPivot(arr);

    if (target >= arr[pivot] && target <= arr[n - 1]) {
        return binarySearch(arr, pivot, n - 1, target);
    }
    return binarySearch(arr, 0, pivot - 1, target);
}

// Searches a rotated sorted array in one pass by checking which half is sorted
int searchRotated(const vector<int>& arr, int target) {
    int start = 0;
    int end = arr.size() - 1;

    while (start <= end) {
        int mid = start + (end - start) / 2;

        if (arr[mid] == target) return mid;

        if (arr[start] <= arr[mid]) {
            if (arr[start] <= target && target < arr[mid]) {
                end = mid - 1;
            } else {
                start = mid + 1;
            }
        } else {
            if (arr[mid] < target && target <= arr[end]) {
                start = mid + 1;
            } else {
                end = mid - 1;
            }
        }
    }
    return -1;
}

// Returns the index of target in a sorted array, or -1 (works best on evenly spread values)
int interpolationSearch(const vector<int>& arr, int target) {
    int low = 0;
    int high = arr.size() - 1;

    while (low <= high && target >= arr[low] && target <= arr[high]) {
        if (arr[low] == arr[high]) {
            return arr[low] == target ? low : -1;
        }

        int pos = low + (long long)(target - arr[low]) * (high - low) / (arr[high] - arr[low]);

        if (arr[pos] == target) {
            return pos;
        } else if (arr[pos] < target) {
            low = pos + 1;
        } else {
            high = pos - 1;
        }
    }
    return -1;
}

int main() {
    vector<int> sorted = {1, 3, 4, 7, 7, 9, 90};

    cout << "Binary search for 7: " << binarySearch(sorted, 0, sorted.size() - 1, 7) << endl;
    cout << "Lower bound of 7: " << lowerBound(sorted, 7) << endl;
    cout << "Upper bound of 7: " << upperBound(sorted, 7) << endl;
    cout << "Interpolation search for 90: " << interpolationSearch(sorted, 90) << endl;

    vector<int> rotated = {7, 9, 1, 2, 3};
    cout << "\nPivot of {7, 9, 1, 2, 3}: " << getPivot(rotated) << endl;
    cout << "Search 2 (using pivot): " << searchRotatedUsingPivot(rotated, 2) << endl;
    cout << "Search 9 (one pass): " << searchRotated(rotated, 9) << endl;

    return 0;
}
