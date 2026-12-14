/*
    Largest Number (LeetCode 179)

    Given a list of non-negative integers nums, arrange them such that they form
    the largest number and return it.

    Since the result may be very large, return it as a string instead of an
    integer. The result must not have leading zeros, so if every number is 0
    the answer is "0".

    Constraints:
    1 <= nums.length <= 100
    0 <= nums[i] <= 10^9

    Input:  nums = [10, 2]
    Output: "210"

    Input:  nums = [3, 30, 34, 5, 9]
    Output: "9534330"

    Input:  nums = [0, 0]
    Output: "0"
    Explanation: "00" is not a valid answer, it must be "0".

    Input:  nums = [1]
    Output: "1"

    Input:  nums = [432, 43243]
    Output: "43243432"
    Explanation: "43243" + "432" is larger than "432" + "43243".

    Input:  nums = [8308, 8308, 830]
    Output: "83088308830"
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
    cout << "\"" << largestNumber({10, 2}) << "\"" << endl;
    cout << "\"" << largestNumber({3, 30, 34, 5, 9}) << "\"" << endl;
    cout << "\"" << largestNumber({0, 0}) << "\"" << endl;
    cout << "\"" << largestNumber({1}) << "\"" << endl;
    cout << "\"" << largestNumber({432, 43243}) << "\"" << endl;
    cout << "\"" << largestNumber({8308, 8308, 830}) << "\"" << endl;
    return 0;
}
