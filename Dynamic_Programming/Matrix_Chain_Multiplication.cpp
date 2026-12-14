/*
    Matrix Chain Multiplication (GeeksforGeeks)

    You are given an array arr[] that describes the dimensions of a chain of
    matrices: matrix i (for i >= 1) has dimensions arr[i - 1] x arr[i], so an
    array of size n describes n - 1 matrices.

    Multiplying a p x q matrix by a q x r matrix costs p * q * r scalar
    multiplications. Matrix multiplication is associative, so the chain can be
    bracketed in many ways; the result is the same but the cost is not. Find
    the minimum number of scalar multiplications needed to multiply the whole
    chain. The matrices must stay in the given order; only the bracketing can
    change. A single matrix needs no multiplication.

    Constraints:
        2 <= arr.size() <= 100
        1 <= arr[i] <= 200

    Input:  arr = [40, 20, 30, 10, 30]
    Output: 26000
    Explanation: (A * (B * C)) * D = 20*30*10 + 40*20*10 + 40*10*30 = 26000

    Input:  arr = [10, 20, 30, 40, 30]
    Output: 30000
    Explanation: ((A * B) * C) * D = 10*20*30 + 10*30*40 + 10*40*30 = 30000

    Input:  arr = [2, 1, 3, 4]
    Output: 20
    Explanation: (A * B) * C = 2*1*3 + 2*3*4 = 30, A * (B * C) = 1*3*4 + 2*1*4 = 20

    Input:  arr = [1, 2, 3, 4, 3]
    Output: 30
    Explanation: ((A * B) * C) * D = 1*2*3 + 1*3*4 + 1*4*3 = 30

    Input:  arr = [10, 20, 30]
    Output: 6000
    Explanation: a single pair of matrices, multiplied once: 10*20*30.

    Input:  arr = [3, 4]
    Output: 0
    Explanation: only one matrix, nothing to multiply.
*/

#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

// Interval DP: dp[i][j] = cheapest way to multiply matrices i..j.
// Try every split k: (i..k) * (k+1..j) costs arr[i-1] * arr[k] * arr[j] extra: O(n^3)
int matrixChainOrder(const vector<int>& arr) {
    int n = arr.size();
    vector<vector<int>> dp(n, vector<int>(n, 0));

    for (int len = 2; len < n; len++) {
        for (int i = 1; i + len - 1 < n; i++) {
            int j = i + len - 1;
            dp[i][j] = INT_MAX;
            for (int k = i; k < j; k++) {
                int cost = dp[i][k] + dp[k + 1][j] + arr[i - 1] * arr[k] * arr[j];
                dp[i][j] = min(dp[i][j], cost);
            }
        }
    }
    return dp[1][n - 1];
}

int main() {
    cout << matrixChainOrder({40, 20, 30, 10, 30}) << endl;
    cout << matrixChainOrder({10, 20, 30, 40, 30}) << endl;
    cout << matrixChainOrder({2, 1, 3, 4}) << endl;
    cout << matrixChainOrder({1, 2, 3, 4, 3}) << endl;
    cout << matrixChainOrder({10, 20, 30}) << endl;
    cout << matrixChainOrder({3, 4}) << endl;
    return 0;
}
