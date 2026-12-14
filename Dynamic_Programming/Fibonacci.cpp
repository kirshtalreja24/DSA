#include <iostream>
#include <vector>
using namespace std;

// Plain recursion: O(2^n)
int fibRecursion(int n) {
    if (n <= 1) return n;
    return fibRecursion(n - 1) + fibRecursion(n - 2);
}

// Top-down DP (memoization): O(n)
int fibMemoization(int n, vector<int>& dp) {
    if (n <= 1) return n;
    if (dp[n] != -1) return dp[n];

    return dp[n] = fibMemoization(n - 1, dp) + fibMemoization(n - 2, dp);
}

// Bottom-up DP (tabulation): O(n)
int fibTabulation(int n) {
    if (n <= 1) return n;

    vector<int> dp(n + 1, 0);
    dp[1] = 1;
    for (int i = 2; i <= n; i++) {
        dp[i] = dp[i - 1] + dp[i - 2];
    }
    return dp[n];
}

int main() {
    int n = 10;

    cout << "Recursion:   " << fibRecursion(n) << endl;

    vector<int> dp(n + 1, -1);
    cout << "Memoization: " << fibMemoization(n, dp) << endl;

    cout << "Tabulation:  " << fibTabulation(n) << endl;

    return 0;
}
