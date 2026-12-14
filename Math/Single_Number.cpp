/*
    Single Number (LeetCode 136)

    Every element appears twice except for one. Find that single one in O(n) time
    and O(1) extra space.

    Input:  nums = [4, 1, 2, 1, 2]
    Output: 4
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
    vector<int> nums = {4, 1, 2, 1, 2};
    cout << singleNumber(nums) << endl;
    return 0;
}
