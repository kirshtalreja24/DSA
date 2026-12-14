#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Returns the maximum sum of any window of size k
int maxWindowSum(const vector<int>& arr, int k) {
    int n = arr.size();
    if (k <= 0 || k > n) return 0;

    int sum = 0;
    for (int i = 0; i < k; i++) {
        sum += arr[i];
    }

    int maxSum = sum;
    for (int i = k; i < n; i++) {
        sum += arr[i] - arr[i - k];
        maxSum = max(maxSum, sum);
    }

    return maxSum;
}

int main() {
    vector<int> arr = {-1, 2, 3, 4, 5, -1};
    int k = 4;

    cout << "Maximum sum of a window of size " << k << ": " << maxWindowSum(arr, k) << endl;

    return 0;
}
