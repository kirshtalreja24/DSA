/*
    Reverse Words in a String (LeetCode 151)

    Given an input string s, reverse the order of the words.

    A word is defined as a sequence of non-space characters. The words in s
    will be separated by at least one space.

    Return a string of the words in reverse order concatenated by a single
    space.

    Note that s may contain leading or trailing spaces or multiple spaces
    between two words. The returned string should only have a single space
    separating the words. Do not include any extra spaces.

    Constraints:
    1 <= s.length <= 10^4
    s contains English letters (upper-case and lower-case), digits, and spaces ' '.
    There is at least one word in s.

    Input:  s = "the sky is blue"
    Output: "blue is sky the"

    Input:  s = "  hello world  "
    Output: "world hello"
    Explanation: Your reversed string should not contain leading or trailing spaces.

    Input:  s = "a good   example"
    Output: "example good a"
    Explanation: You need to reduce multiple spaces between two words to a
    single space in the reversed string.

    Input:  s = "a"
    Output: "a"

    Input:  s = "  Bob    Loves  Alice   "
    Output: "Alice Loves Bob"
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
    cout << "\"" << reverseWords("a good   example") << "\"" << endl;
    cout << "\"" << reverseWords("a") << "\"" << endl;
    cout << "\"" << reverseWords("  Bob    Loves  Alice   ") << "\"" << endl;
    return 0;
}
