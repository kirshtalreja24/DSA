/*
    K-th Symbol in Grammar (LeetCode 779)

    Row 1 is "0". Each next row replaces every 0 with "01" and every 1 with "10".
    Return the k-th symbol (1-indexed) in row n.

        Row 1: 0
        Row 2: 01
        Row 3: 0110
        Row 4: 01101001

    Input:  n = 4, k = 5
    Output: 1
*/

#include <iostream>
using namespace std;

// The first half of a row equals the previous row, and the second half is its complement
int kthGrammar(int n, int k) {
    if (n == 1) return 0;

    int half = 1 << (n - 2);
    if (k <= half) {
        return kthGrammar(n - 1, k);
    }
    return 1 - kthGrammar(n - 1, k - half);
}

int main() {
    cout << kthGrammar(4, 5) << endl;
    return 0;
}
