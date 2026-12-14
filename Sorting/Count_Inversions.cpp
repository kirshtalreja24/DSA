/*
    Count Inversions (GeeksforGeeks)

    Given an array of integers arr[], find the inversion count of the array.

    Two elements arr[i] and arr[j] form an inversion if arr[i] > arr[j] and
    i < j.

    The inversion count shows how far (or close) the array is from being sorted.
    If the array is already sorted, the inversion count is 0. If the array is
    sorted in reverse order, the inversion count is the maximum possible.

    Constraints:
    1 <= arr.size() <= 10^5
    1 <= arr[i] <= 10^4

    Input:  arr = [2, 4, 1, 3, 5]
    Output: 3
    Explanation: the inversions are (2, 1), (4, 1) and (4, 3).

    Input:  arr = [2, 3, 4, 5, 6]
    Output: 0
    Explanation: the array is already sorted.

    Input:  arr = [10, 10, 10]
    Output: 0
    Explanation: equal elements do not form an inversion.

    Input:  arr = [5, 4, 3, 2, 1]
    Output: 10
    Explanation: reverse sorted, so every pair is an inversion (5 * 4 / 2 = 10).

    Input:  arr = [1]
    Output: 0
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
    vector<vector<int>> tests = {
        {2, 4, 1, 3, 5},
        {2, 3, 4, 5, 6},
        {10, 10, 10},
        {5, 4, 3, 2, 1},
        {1}
    };

    for (vector<int>& arr : tests) {
        cout << countInversions(arr, 0, arr.size() - 1) << endl;
    }
    return 0;
}
