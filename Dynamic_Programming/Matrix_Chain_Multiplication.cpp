/*
    Matrix Chain Multiplication

    Matrix i has dimensions arr[i - 1] x arr[i]. Return the minimum number of
    scalar multiplications needed to multiply the whole chain.

    Input:  arr = [40, 20, 30, 10, 30]
    Output: 26000

    Input:  arr = [10, 20, 30, 40, 30]
    Output: 30000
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
    return 0;
}
