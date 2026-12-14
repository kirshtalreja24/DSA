#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

// Returns the maximum sum of a contiguous subarray (Kadane's algorithm)
long long maxSubarraySum(const vector<int>& arr) {
    long long currentSum = 0;
    long long maxSum = LLONG_MIN;

    for (int x : arr) {
        currentSum += x;
        maxSum = max(maxSum, currentSum);
        if (currentSum < 0) {
            currentSum = 0;
        }
    }

    return maxSum;
}

int main() {
    vector<int> arr = {-2, 1, -3, 4, -1, 2, 1, -5, 4};

    cout << "Maximum subarray sum: " << maxSubarraySum(arr) << endl;

    return 0;
}
