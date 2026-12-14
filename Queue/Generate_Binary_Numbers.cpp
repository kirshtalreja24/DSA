/*
    Generate Binary Numbers from 1 to N (GeeksforGeeks)

    Print the binary representation of every number from 1 to n.

    Input:  n = 5
    Output: 1 10 11 100 101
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
    return 0;
}
