/*
    Count Inversions (GeeksforGeeks)

    Count the pairs (i, j) with i < j and arr[i] > arr[j]. This shows how far the
    array is from being sorted.

    Input:  arr = [2, 4, 1, 3, 5]
    Output: 3
    (the pairs (2, 1), (4, 1), (4, 3))
*/

#include <iostream>
#include <vector>
using namespace std;

// When an element from the right half is placed first, it forms an inversion
// with every element still remaining in the left half
long long mergeAndCount(vector<int>& arr, int low, int mid, int high) {
    vector<int> temp;
    int left = low, right = mid + 1;
    long long count = 0;

    while (left <= mid && right <= high) {
        if (arr[left] <= arr[right]) {
            temp.push_back(arr[left++]);
        } else {
            temp.push_back(arr[right++]);
            count += mid - left + 1;
        }
    }
    while (left <= mid) temp.push_back(arr[left++]);
    while (right <= high) temp.push_back(arr[right++]);

    for (int i = low; i <= high; i++) arr[i] = temp[i - low];
    return count;
}

// Merge sort that counts inversions along the way: O(n log n)
long long countInversions(vector<int>& arr, int low, int high) {
    if (low >= high) return 0;

    int mid = low + (high - low) / 2;
    long long count = countInversions(arr, low, mid);
    count += countInversions(arr, mid + 1, high);
    count += mergeAndCount(arr, low, mid, high);
    return count;
}

int main() {
    vector<int> arr = {2, 4, 1, 3, 5};
    cout << countInversions(arr, 0, arr.size() - 1) << endl;
    return 0;
}
