/*
    Remove K Digits (LeetCode 402)

    Given a string num representing a non-negative integer, and an integer k,
    return the smallest possible integer after removing exactly k digits from
    num. The remaining digits keep their original order.

    The result must not contain leading zeros. If every digit is removed, or
    only zeros remain, the result is "0".

    Constraints:
    - 1 <= k <= num.length <= 10^5
    - num consists of only digits
    - num does not have any leading zeros except for the zero itself

    Input:  num = "1432219", k = 3
    Output: "1219"
    Explanation: Remove 4, 3 and 2 to form the smallest number 1219.

    Input:  num = "10200", k = 1
    Output: "200"
    Explanation: Remove the leading 1; the leading zero of "0200" is dropped.

    Input:  num = "10", k = 2
    Output: "0"
    Explanation: k equals the length, so nothing is left, which is 0.

    Input:  num = "112", k = 1
    Output: "11"
    Explanation: Digits never decrease, so the last digit is removed.

    Input:  num = "54321", k = 2
    Output: "321"
    Explanation: Digits are decreasing, so the first two digits are removed.

    Input:  num = "9", k = 1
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
    cout << "\"" << removeKdigits("1432219", 3) << "\"" << endl;
    cout << "\"" << removeKdigits("10200", 1) << "\"" << endl;
    cout << "\"" << removeKdigits("10", 2) << "\"" << endl;
    cout << "\"" << removeKdigits("112", 1) << "\"" << endl;
    cout << "\"" << removeKdigits("54321", 2) << "\"" << endl;
    cout << "\"" << removeKdigits("9", 1) << "\"" << endl;
    return 0;
}
