#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
using namespace std;

struct Student {
    string name;
    int marks;
};

// A comparator returns true when a should come before b
bool byMarksDescending(const Student& a, const Student& b) {
    return a.marks > b.marks;
}

// Sorts characters by decreasing frequency, and by decreasing character when frequencies tie
string sortByFrequency(string s) {
    map<char, int> freq;
    for (char c : s) freq[c]++;

    sort(s.begin(), s.end(), [&](char a, char b) {
        if (freq[a] == freq[b]) return a > b;
        return freq[a] > freq[b];
    });
    return s;
}

int main() {
    cout << sortByFrequency("hellloooo geek") << endl;

    cout << "\n--- pairs sorted by second, then by first descending ---\n";
    vector<pair<int, int>> pairs = {{1, 3}, {4, 1}, {2, 3}, {5, 2}};
    sort(pairs.begin(), pairs.end(), [](const pair<int, int>& a, const pair<int, int>& b) {
        if (a.second != b.second) return a.second < b.second;
        return a.first > b.first;
    });
    for (auto& p : pairs) cout << "(" << p.first << ", " << p.second << ") ";
    cout << endl;

    cout << "\n--- structs with a comparator function ---\n";
    vector<Student> students = {{"Ali", 80}, {"Sara", 95}, {"Omar", 80}, {"Zara", 70}};
    // stable_sort keeps students with equal marks in their original order (Ali before Omar)
    stable_sort(students.begin(), students.end(), byMarksDescending);
    for (auto& s : students) cout << s.name << " " << s.marks << endl;

    cout << "\n--- strings by length, then alphabetically ---\n";
    vector<string> words = {"pear", "fig", "apple", "kiwi", "date"};
    sort(words.begin(), words.end(), [](const string& a, const string& b) {
        if (a.size() != b.size()) return a.size() < b.size();
        return a < b;
    });
    for (auto& w : words) cout << w << " ";
    cout << endl;

    return 0;
}
