/*
    Majority Element (LeetCode 169)

    Return the element that appears more than n / 2 times. The majority element
    always exists.

    Input:  nums = [2, 2, 1, 1, 1, 2, 2]
    Output: 2
*/

#include <iostream>
#include <vector>
using namespace std;

// Boyer-Moore voting: a different element cancels one vote of the candidate: O(n), O(1) space
int majorityElement(const vector<int>& nums) {
    int candidate = 0;
    int count = 0;

    for (int x : nums) {
        if (count == 0) candidate = x;
        count += (x == candidate) ? 1 : -1;
    }
    return candidate;
}

int main() {
    vector<int> nums = {2, 2, 1, 1, 1, 2, 2};
    cout << majorityElement(nums) << endl;
    return 0;
}
