/*
    GCD and LCM of an Array

    Given an array nums of positive integers, return:
        - GCD: the greatest common divisor, the largest positive integer that divides
          every number in the array.
        - LCM: the least common multiple, the smallest positive integer that is
          divisible by every number in the array.
    Both are built pairwise: gcd(a, b, c) = gcd(gcd(a, b), c), and the same for lcm,
    using lcm(a, b) = a / gcd(a, b) * b. For a single element, both equal that element.

    Constraints:
        1 <= nums.length <= 10^5
        1 <= nums[i] <= 10^9
        The LCM fits in a signed 64-bit integer.

    Input:  nums = [4, 6, 8]
    Output: GCD = 2, LCM = 24

    Input:  nums = [5]
    Output: GCD = 5, LCM = 5

    Input:  nums = [7, 13]
    Output: GCD = 1, LCM = 91
    Explanation: coprime numbers have GCD 1 and LCM equal to their product

    Input:  nums = [12, 18, 24, 36]
    Output: GCD = 6, LCM = 72

    Input:  nums = [1000000000, 999999999]
    Output: GCD = 1, LCM = 999999999000000000
*/

#include <iostream>
#include <vector>
using namespace std;

// Euclid's algorithm: gcd(a, b) = gcd(b, a % b)
long long gcd(long long a, long long b) {
    return b == 0 ? a : gcd(b, a % b);
}

// Divides before multiplying to reduce overflow
long long lcm(long long a, long long b) {
    return a / gcd(a, b) * b;
}

int main() {
    vector<vector<long long>> tests = {
        {4, 6, 8},
        {5},
        {7, 13},
        {12, 18, 24, 36},
        {1000000000, 999999999}
    };

    for (const vector<long long>& nums : tests) {
        long long g = nums[0], l = nums[0];
        for (int i = 1; i < (int)nums.size(); i++) {
            g = gcd(g, nums[i]);
            l = lcm(l, nums[i]);
        }

        cout << "GCD = " << g << ", LCM = " << l << endl;
    }
    return 0;
}
