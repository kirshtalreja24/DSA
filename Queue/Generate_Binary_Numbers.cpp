/*
    Generate Binary Numbers from 1 to N (GeeksforGeeks)

    Given a number n, generate all binary numbers with decimal values from 1 to
    n, in increasing order, and print them separated by spaces. Each binary
    number is written without leading zeros.

    Constraints:
    - 1 <= n <= 10^6

    Input:  n = 5
    Output: 1 10 11 100 101

    Input:  n = 1
    Output: 1

    Input:  n = 2
    Output: 1 10

    Input:  n = 8
    Output: 1 10 11 100 101 110 111 1000
    Explanation: 8 is a power of two, so the last number gets one more digit.

    Input:  n = 10
    Output: 1 10 11 100 101 110 111 1000 1001 1010
*/

#include <iostream>
#include <queue>
#include <string>
using namespace std;

// BFS over binary strings: each number s produces the next two, s + "0" and s + "1"
void generateBinary(int n) {
    queue<string> q;
    q.push("1");

    for (int i = 0; i < n; i++) {
        string s = q.front();
        q.pop();
        cout << s << " ";

        q.push(s + "0");
        q.push(s + "1");
    }
    cout << endl;
}

int main() {
    generateBinary(5);
    generateBinary(1);
    generateBinary(2);
    generateBinary(8);
    generateBinary(10);
    return 0;
}
