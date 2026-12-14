/*
    Reverse Words in a String (LeetCode 151)

    Reverse the order of the words. Words are separated by spaces; the result
    must have single spaces between words and no leading or trailing spaces.

    Input:  s = "the sky is blue"
    Output: "blue is sky the"

    Input:  s = "  hello world  "
    Output: "world hello"
*/

#include <iostream>
#include <string>
#include <sstream>
using namespace std;

// Reads words left to right and puts each new word in front of the result
string reverseWords(const string& s) {
    istringstream stream(s);
    string word, result;

    while (stream >> word) {
        result = result.empty() ? word : word + " " + result;
    }
    return result;
}

int main() {
    cout << "\"" << reverseWords("the sky is blue") << "\"" << endl;
    cout << "\"" << reverseWords("  hello world  ") << "\"" << endl;
    return 0;
}
