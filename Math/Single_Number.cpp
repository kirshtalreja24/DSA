/*
    Single Number (LeetCode 136)

    Given a non-empty array of integers nums, every element appears twice except for
    one. Find that single one. You must implement a solution with linear runtime
    complexity, O(n), and use only constant extra space, O(1).

    Constraints:
        1 <= nums.length <= 3 * 10^4
        -3 * 10^4 <= nums[i] <= 3 * 10^4
        Each element in the array appears twice except for one element which appears only once.

    Input:  nums = [4, 1, 2, 1, 2]
    Output: 4

    Input:  nums = [2, 2, 1]
    Output: 1

    Input:  nums = [1]
    Output: 1
    Explanation: a single-element array, so that element is the answer

    Input:  nums = [-1, -1, -2]
    Output: -2

    Input:  nums = [30000, -30000, 30000]
    Output: -30000
*/

#include <iostream>
#include <vector>
using namespace std;

// XOR cancels pairs (a ^ a = 0, a ^ 0 = a), leaving only the single number
int singleNumber(const vector<int>& nums) {
    int result = 0;
    for (int x : nums) result ^= x;
    return result;
}

int main() {
    cout << singleNumber({4, 1, 2, 1, 2}) << endl;
    cout << singleNumber({2, 2, 1}) << endl;
    cout << singleNumber({1}) << endl;
    cout << singleNumber({-1, -1, -2}) << endl;
    cout << singleNumber({30000, -30000, 30000}) << endl;
    return 0;
}
