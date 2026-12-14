#include <iostream>
using namespace std;

// Counts the ways to go from (i, j) to (n-1, m-1) moving only right or down
int countPaths(int i, int j, int n, int m) {
    if (i >= n || j >= m) return 0;
    if (i == n - 1 && j == m - 1) return 1;

    return countPaths(i, j + 1, n, m) + countPaths(i + 1, j, n, m);
}

int main() {
    int n = 3, m = 3;

    cout << "Number of paths in a " << n << "x" << m << " grid: " << countPaths(0, 0, n, m) << endl;

    return 0;
}
