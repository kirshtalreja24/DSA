/*
    K-th Symbol in Grammar (LeetCode 779)

    We build a table of n rows (1-indexed). We start by writing 0 in the 1st
    row. Then, in every subsequent row, we look at the previous row and replace
    each occurrence of 0 with 01, and each occurrence of 1 with 10.

    For example, for n = 3, the 1st row is 0, the 2nd row is 01, and the 3rd
    row is 0110.

    Given two integers n and k, return the k-th (1-indexed) symbol in the n-th
    row of the table.

        Row 1: 0
        Row 2: 01
        Row 3: 0110
        Row 4: 01101001

    Constraints:
        1 <= n <= 30
        1 <= k <= 2^(n - 1)

    Input:  n = 1, k = 1
    Output: 0
    Explanation: Row 1 is "0".

    Input:  n = 2, k = 1
    Output: 0
    Explanation: Row 2 is "01", its 1st symbol is 0.

    Input:  n = 2, k = 2
    Output: 1
    Explanation: Row 2 is "01", its 2nd symbol is 1.

    Input:  n = 4, k = 5
    Output: 1
    Explanation: Row 4 is "01101001", its 5th symbol is 1.

    Input:  n = 30, k = 536870912
    Output: 1
    Explanation: k is the last position of the largest row.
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
    cout << kthGrammar(1, 1) << endl;
    cout << kthGrammar(2, 1) << endl;
    cout << kthGrammar(2, 2) << endl;
    cout << kthGrammar(4, 5) << endl;
    cout << kthGrammar(30, 536870912) << endl;
    return 0;
}
