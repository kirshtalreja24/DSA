/*
    GCD and LCM of an Array

    Return the greatest common divisor and the least common multiple of all the
    numbers in the array.

    Input:  nums = [4, 6, 8]
    Output: GCD = 2, LCM = 24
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
    vector<long long> nums = {4, 6, 8};

    long long g = nums[0], l = nums[0];
    for (int i = 1; i < (int)nums.size(); i++) {
        g = gcd(g, nums[i]);
        l = lcm(l, nums[i]);
    }

    cout << "GCD = " << g << ", LCM = " << l << endl;
    return 0;
}
