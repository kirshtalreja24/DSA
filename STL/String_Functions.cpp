/*
    std::string Functions

    Common string operations: building, searching, slicing, converting and
    splitting.
*/

#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <algorithm>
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

int main() {
    string s = "Hello";
    s += " World";
    s.push_back('!');
    cout << s << " (length " << s.size() << ")" << endl;

    cout << "\n--- access and slicing ---\n";
    cout << "first: " << s.front() << ", last: " << s.back() << ", s[4]: " << s[4] << endl;
    cout << "substr(6, 5): " << s.substr(6, 5) << endl;

    cout << "\n--- searching ---\n";
    cout << "find \"World\": " << s.find("World") << endl;
    cout << "find 'o' from the right: " << s.rfind('o') << endl;
    if (s.find("xyz") == string::npos) cout << "\"xyz\" not found" << endl;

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

    cout << "\n--- reverse and sort ---\n";
    string r = "stressed";
    reverse(r.begin(), r.end());
    cout << "reversed: " << r << endl;
    string sorted = "banana";
    sort(sorted.begin(), sorted.end());
    cout << "sorted: " << sorted << endl;

    cout << "\n--- number conversions ---\n";
    int n = stoi("42");
    long long big = stoll("9000000000");
    double d = stod("3.14");
    cout << n + 1 << " " << big << " " << d << endl;
    cout << "to_string(123) + \"4\" = " << to_string(123) + "4" << endl;
    cout << "char to int: " << ('7' - '0') << ", int to char: " << (char)('a' + 2) << endl;

    cout << "\n--- comparing ---\n";
    cout << "\"apple\" < \"banana\": " << (string("apple") < string("banana") ? "true" : "false") << endl;
    cout << "compare: " << string("abc").compare("abd") << endl;

    cout << "\n--- splitting and reading words ---\n";
    for (const string& part : split("a,b,,c", ',')) cout << "[" << part << "] ";
    cout << endl;

    stringstream words("  read   these words ");
    string word;
    while (words >> word) cout << word << "|";
    cout << endl;

    return 0;
}
