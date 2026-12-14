/*
    std::string Functions

    Common string operations: building, searching, slicing, converting and
    splitting. n is the length of the string, m the length of the other string.

    Building
        s += t, s + t, s.append(t)       O(m) to add, s + t makes a new string
        s.push_back(c), s.pop_back()     O(1) amortized, pop_back on an empty string is undefined
        string(k, c)                     k copies of c
        s.size() / s.length() / s.empty()   size() returns an unsigned size_t, so s.size() - 1 wraps
                                            around when s is empty

    Access and slicing
        s[i], s.at(i)                    O(1), at throws out_of_range, [] does not check
        s.front(), s.back()              undefined on an empty string
        s.substr(pos, len)               O(len), len is cut to the end of the string,
                                         substr(pos) goes to the end, throws out_of_range if pos > size()

    Searching (all return string::npos when nothing is found, compare with == string::npos)
        s.find(t [, pos])                first match starting at pos, O(n * m) worst case
        s.rfind(t)                       last match
        s.find_first_of(chars)           first character that is any of chars
        s.find_last_of(chars)            last character that is any of chars
        s.find_first_not_of(chars)       first character not in chars, used to trim the left side
        s.find_last_not_of(chars)        last character not in chars, used to trim the right side
        npos is the largest size_t value, do not store it in an int

    Modifying
        s.insert(pos, t), s.erase(pos, len), s.replace(pos, len, t)   O(n)
        s.erase(pos) with no length erases to the end
        s.clear()                        size becomes 0

    Characters (<cctype>, cast to unsigned char first)
        isalpha, isdigit, isalnum, isspace, isupper, islower, toupper, tolower
        c - '0' turns a digit character into its value, 'a' + k gives the k-th letter

    Algorithms on strings
        reverse, sort, count, transform work because a string is a container of chars, O(n) or O(n log n)

    Number conversions
        stoi, stol, stoll, stod          read a leading number, skip leading spaces, stop at the first bad character
                                         throw invalid_argument if there is no number at the start
                                         throw out_of_range if the value does not fit
        to_string(x)                     number to string, for double it prints 6 decimal places

    Comparing
        ==, <, > compare lexicographically, "Zebra" < "apple" because uppercase letters come first in ASCII
        a.compare(b)                     negative, 0 or positive, only the sign is guaranteed

    Splitting
        getline(stringstream, part, delim)   keeps empty parts between two delimiters, drops one trailing empty part
        stringstream >> word                 splits on any whitespace and skips empty parts

    Output:
    Hello World! (length 12)

    --- building ---
    string(3, '*'): ***
    append: abcdef
    empty string: empty 1, size 0

    --- access and slicing ---
    first: H, last: !, s[4]: o
    substr(6, 5): World
    substr(6): World!
    substr(9, 100): ld!
    substr(12): "" (pos == size is allowed)
    at(50): out_of_range
    substr(13): out_of_range

    --- searching ---
    find "World": 6
    find 'o' from the right: 7
    "xyz" not found
    find 'o' starting at 5: 7
    find "l" counts: 3
    find_first_of "aeiou": 1
    find_last_of "aeiou": 7
    find_first_of "xyz": npos
    find on empty string: npos

    --- trimming spaces ---
    trim "   padded text  ": [padded text]
    trim "     ": []
    trim "none": [none]

    --- modifying ---
    insert: Hello, World!
    erase: Hello World!
    replace: Hello C++!
    pop_back: Hello C++
    erase(5): Hello
    replace every "ab" with "x": x-x-x
    clear: size 0

    --- case and characters ---
    HELLO WORLD! | hello world!
    "abc123!" has 3 letters and 3 digits
    "A1 b2" has 4 alnum, 1 space, 1 upper
    letter 'c' is number 3 in the alphabet

    --- reverse and sort ---
    reversed: desserts
    sorted: aaabnn
    sorted descending: nnbaaa
    "level" is a palindrome: 1
    "hello" is a palindrome: 0
    count of 'a' in banana: 3

    --- number conversions ---
    43 9000000000 3.14
    to_string(123) + "4" = 1234
    char to int: 7, int to char: c
    stoi("  -17") = -17
    stoi("42abc") = 42
    stoi("abc"): invalid_argument
    stoi("99999999999"): out_of_range
    to_string(2.5) = 2.500000

    --- comparing ---
    "apple" < "banana": true
    "Zebra" < "apple": true
    "app" < "apple": true
    compare("abc", "abd") < 0: true
    compare("abc", "abc") == 0: true

    --- splitting and reading words ---
    [a] [b] [] [c]
    split "a,b,": [a] [b]
    split "": 0 parts
    read|these|words|
    sum of "10 -4 7": 13
    joined with accumulate: one two three
*/

#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <stdexcept>
#include <cctype>
using namespace std;

// Splits a string on a delimiter character
vector<string> split(const string& s, char delimiter) {
    vector<string> parts;
    stringstream ss(s);
    string part;
    while (getline(ss, part, delimiter)) parts.push_back(part);
    return parts;
}

// Removes spaces from both ends
string trim(const string& s) {
    size_t start = s.find_first_not_of(' ');
    if (start == string::npos) return "";
    size_t end = s.find_last_not_of(' ');
    return s.substr(start, end - start + 1);
}

// Prints a position or npos
void printPos(const string& label, size_t pos) {
    cout << label << ": ";
    if (pos == string::npos) cout << "npos" << endl;
    else cout << pos << endl;
}

int main() {
    string s = "Hello";
    s += " World";
    s.push_back('!');
    cout << s << " (length " << s.size() << ")" << endl;

    cout << "\n--- building ---\n";
    cout << "string(3, '*'): " << string(3, '*') << endl;
    string ab = "abc";
    ab.append("def");
    cout << "append: " << ab << endl;
    string blank;
    cout << "empty string: empty " << blank.empty() << ", size " << blank.size() << endl;

    cout << "\n--- access and slicing ---\n";
    cout << "first: " << s.front() << ", last: " << s.back() << ", s[4]: " << s[4] << endl;
    cout << "substr(6, 5): " << s.substr(6, 5) << endl;
    cout << "substr(6): " << s.substr(6) << endl;
    cout << "substr(9, 100): " << s.substr(9, 100) << endl;
    cout << "substr(12): \"" << s.substr(12) << "\" (pos == size is allowed)" << endl;
    try {
        s.at(50);
    } catch (const out_of_range&) {
        cout << "at(50): out_of_range" << endl;
    }
    try {
        s.substr(13);
    } catch (const out_of_range&) {
        cout << "substr(13): out_of_range" << endl;
    }

    cout << "\n--- searching ---\n";
    cout << "find \"World\": " << s.find("World") << endl;
    cout << "find 'o' from the right: " << s.rfind('o') << endl;
    if (s.find("xyz") == string::npos) cout << "\"xyz\" not found" << endl;
    cout << "find 'o' starting at 5: " << s.find('o', 5) << endl;
    int matches = 0;
    for (size_t pos = s.find("l"); pos != string::npos; pos = s.find("l", pos + 1)) matches++;
    cout << "find \"l\" counts: " << matches << endl;
    printPos("find_first_of \"aeiou\"", s.find_first_of("aeiou"));
    printPos("find_last_of \"aeiou\"", s.find_last_of("aeiou"));
    printPos("find_first_of \"xyz\"", s.find_first_of("xyz"));
    printPos("find on empty string", blank.find("a"));

    cout << "\n--- trimming spaces ---\n";
    for (string raw : {"   padded text  ", "     ", "none"}) cout << "trim \"" << raw << "\": [" << trim(raw) << "]" << endl;

    cout << "\n--- modifying ---\n";
    string t = s;
    t.insert(5, ",");
    cout << "insert: " << t << endl;
    t.erase(5, 1);
    cout << "erase: " << t << endl;
    t.replace(6, 5, "C++");
    cout << "replace: " << t << endl;
    t.pop_back();
    cout << "pop_back: " << t << endl;
    t.erase(5);
    cout << "erase(5): " << t << endl;

    string many = "ab-ab-ab";
    for (size_t pos = many.find("ab"); pos != string::npos; pos = many.find("ab", pos + 1)) many.replace(pos, 2, "x");
    cout << "replace every \"ab\" with \"x\": " << many << endl;
    t.clear();
    cout << "clear: size " << t.size() << endl;

    cout << "\n--- case and characters ---\n";
    string upper = s, lower = s;
    transform(upper.begin(), upper.end(), upper.begin(), ::toupper);
    transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    cout << upper << " | " << lower << endl;

    int letters = 0, digits = 0;
    for (char c : string("abc123!")) {
        if (isalpha((unsigned char)c)) letters++;
        else if (isdigit((unsigned char)c)) digits++;
    }
    cout << "\"abc123!\" has " << letters << " letters and " << digits << " digits" << endl;

    int alnum = 0, spaces = 0, uppers = 0;
    for (char c : string("A1 b2")) {
        if (isalnum((unsigned char)c)) alnum++;
        if (isspace((unsigned char)c)) spaces++;
        if (isupper((unsigned char)c)) uppers++;
    }
    cout << "\"A1 b2\" has " << alnum << " alnum, " << spaces << " space, " << uppers << " upper" << endl;
    cout << "letter 'c' is number " << ('c' - 'a' + 1) << " in the alphabet" << endl;

    cout << "\n--- reverse and sort ---\n";
    string r = "stressed";
    reverse(r.begin(), r.end());
    cout << "reversed: " << r << endl;
    string sorted = "banana";
    sort(sorted.begin(), sorted.end());
    cout << "sorted: " << sorted << endl;
    sort(sorted.rbegin(), sorted.rend());
    cout << "sorted descending: " << sorted << endl;
    for (string w : {"level", "hello"}) cout << "\"" << w << "\" is a palindrome: " << (w == string(w.rbegin(), w.rend())) << endl;
    cout << "count of 'a' in banana: " << count(sorted.begin(), sorted.end(), 'a') << endl;

    cout << "\n--- number conversions ---\n";
    int n = stoi("42");
    long long big = stoll("9000000000");
    double d = stod("3.14");
    cout << n + 1 << " " << big << " " << d << endl;
    cout << "to_string(123) + \"4\" = " << to_string(123) + "4" << endl;
    cout << "char to int: " << ('7' - '0') << ", int to char: " << (char)('a' + 2) << endl;
    cout << "stoi(\"  -17\") = " << stoi("  -17") << endl;
    cout << "stoi(\"42abc\") = " << stoi("42abc") << endl;
    try {
        stoi("abc");
    } catch (const invalid_argument&) {
        cout << "stoi(\"abc\"): invalid_argument" << endl;
    }
    try {
        stoi("99999999999");
    } catch (const out_of_range&) {
        cout << "stoi(\"99999999999\"): out_of_range" << endl;
    }
    cout << "to_string(2.5) = " << to_string(2.5) << endl;

    cout << "\n--- comparing ---\n";
    cout << boolalpha;
    cout << "\"apple\" < \"banana\": " << (string("apple") < string("banana")) << endl;
    cout << "\"Zebra\" < \"apple\": " << (string("Zebra") < string("apple")) << endl;
    cout << "\"app\" < \"apple\": " << (string("app") < string("apple")) << endl;
    cout << "compare(\"abc\", \"abd\") < 0: " << (string("abc").compare("abd") < 0) << endl;
    cout << "compare(\"abc\", \"abc\") == 0: " << (string("abc").compare("abc") == 0) << endl;
    cout << noboolalpha;

    cout << "\n--- splitting and reading words ---\n";
    for (const string& part : split("a,b,,c", ',')) cout << "[" << part << "] ";
    cout << endl;
    cout << "split \"a,b,\": ";
    for (const string& part : split("a,b,", ',')) cout << "[" << part << "] ";
    cout << endl;
    cout << "split \"\": " << split("", ',').size() << " parts" << endl;

    stringstream words("  read   these words ");
    string word;
    while (words >> word) cout << word << "|";
    cout << endl;

    stringstream nums("10 -4 7");
    int value, sum = 0;
    while (nums >> value) sum += value;
    cout << "sum of \"10 -4 7\": " << sum << endl;

    vector<string> parts = {"one", "two", "three"};
    string joined = accumulate(next(parts.begin()), parts.end(), parts[0],
                               [](const string& acc, const string& x) { return acc + " " + x; });
    cout << "joined with accumulate: " << joined << endl;

    return 0;
}
