/*
    Remove K Digits (LeetCode 402)

    Given a non-negative integer num as a string, remove k digits so that the
    remaining number is as small as possible. Return it without leading zeros.

    Input:  num = "1432219", k = 3
    Output: "1219"

    Input:  num = "10200", k = 1
    Output: "200"

    Input:  num = "10", k = 2
    Output: "0"
*/

#include <iostream>
#include <string>
using namespace std;

// Monotonic stack: drop a larger previous digit whenever a smaller one follows, while removals remain: O(n)
string removeKdigits(const string& num, int k) {
    string st;

    for (char c : num) {
        while (k > 0 && !st.empty() && st.back() > c) {
            st.pop_back();
            k--;
        }
        st.push_back(c);
    }

    while (k > 0 && !st.empty()) {
        st.pop_back();
        k--;
    }

    size_t start = st.find_first_not_of('0');
    if (start == string::npos) return "0";
    return st.substr(start);
}

int main() {
    cout << removeKdigits("1432219", 3) << endl;
    cout << removeKdigits("10200", 1) << endl;
    cout << removeKdigits("10", 2) << endl;
    return 0;
}
