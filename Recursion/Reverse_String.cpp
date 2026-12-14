/*
    Reverse String (LeetCode 344)

    Write a function that reverses a string. The input string is given as an
    array of characters s.

    You must do this by modifying the input array in place with O(1) extra
    memory. Here the reversal is done with recursion: swap the two ends, then
    reverse the part in between.

    Constraints:
        1 <= s.length <= 10^5
        s[i] is a printable ASCII character

    Input:  s = ['h', 'e', 'l', 'l', 'o']
    Output: ['o', 'l', 'l', 'e', 'h']

    Input:  s = ['H', 'a', 'n', 'n', 'a', 'h']
    Output: ['h', 'a', 'n', 'n', 'a', 'H']

    Input:  s = ['a']
    Output: ['a']
    Explanation: A single character is already reversed.

    Input:  s = ['a', 'b']
    Output: ['b', 'a']

    Input:  s = ['1', '2', ' ', '#', '!']
    Output: ['!', '#', ' ', '2', '1']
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

// Prints the array as ['a', 'b', ...]
void printChars(const vector<char>& s) {
    cout << "[";
    for (int i = 0; i < (int)s.size(); i++) {
        if (i > 0) cout << ", ";
        cout << "'" << s[i] << "'";
    }
    cout << "]" << endl;
}

int main() {
    vector<vector<char>> tests = {
        {'h', 'e', 'l', 'l', 'o'},
        {'H', 'a', 'n', 'n', 'a', 'h'},
        {'a'},
        {'a', 'b'},
        {'1', '2', ' ', '#', '!'}
    };

    for (vector<char>& s : tests) {
        reverseString(s, 0, s.size() - 1);
        printChars(s);
    }
    return 0;
}
