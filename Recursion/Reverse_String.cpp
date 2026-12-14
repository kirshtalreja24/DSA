/*
    Reverse String (LeetCode 344)

    Reverse an array of characters in place using recursion.

    Input:  s = ['h', 'e', 'l', 'l', 'o']
    Output: ['o', 'l', 'l', 'e', 'h']
*/

#include <iostream>
#include <vector>
using namespace std;

// Swaps the two ends, then reverses the inside
void reverseString(vector<char>& s, int left, int right) {
    if (left >= right) return;

    swap(s[left], s[right]);
    reverseString(s, left + 1, right - 1);
}

int main() {
    vector<char> s = {'h', 'e', 'l', 'l', 'o'};
    reverseString(s, 0, s.size() - 1);

    for (char c : s) cout << c << " ";
    cout << endl;
    return 0;
}
