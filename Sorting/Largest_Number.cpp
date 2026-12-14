/*
    Largest Number (LeetCode 179)

    Arrange a list of non-negative integers so that they form the largest number.
    Return it as a string.

    Input:  nums = [10, 2]
    Output: "210"

    Input:  nums = [3, 30, 34, 5, 9]
    Output: "9534330"
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

// Custom comparator: a goes before b if a + b forms a larger number than b + a
string largestNumber(const vector<int>& nums) {
    vector<string> strs;
    for (int x : nums) strs.push_back(to_string(x));

    sort(strs.begin(), strs.end(), [](const string& a, const string& b) {
        return a + b > b + a;
    });

    if (strs[0] == "0") return "0";

    string result;
    for (const string& s : strs) result += s;
    return result;
}

int main() {
    cout << largestNumber({10, 2}) << endl;
    cout << largestNumber({3, 30, 34, 5, 9}) << endl;
    return 0;
}
