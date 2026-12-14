/*
    Bit Manipulation Basics

    Power of Two (LeetCode 231)
    Given an integer n, return true if it is a power of two. Otherwise, return false.
    An integer n is a power of two if there exists an integer x such that n == 2^x.
    Zero and negative numbers are never powers of two.

    Constraints:
        -2^31 <= n <= 2^31 - 1

        Input:  n = 16      Output: true
        Explanation: 2^4 = 16
        Input:  n = 6       Output: false
        Input:  n = 1       Output: true
        Explanation: 2^0 = 1
        Input:  n = -2147483648     Output: false
        Explanation: negative numbers are not powers of two

    Number of 1 Bits (LeetCode 191)
    Given a positive integer n, write a function that returns the number of set bits
    (bits equal to 1) in its binary representation, also known as the Hamming weight.

    Constraints:
        1 <= n <= 2^31 - 1

        Input:  n = 11 (binary 1011)      Output: 3
        Input:  n = 128 (binary 10000000)     Output: 1
        Input:  n = 2147483645 (binary 1111111111111111111111111111101)      Output: 30

    Counting Bits (LeetCode 338)
    Given an integer n, return an array ans of length n + 1 such that for each i
    (0 <= i <= n), ans[i] is the number of 1's in the binary representation of i.
    Try to do it in O(n) time in a single pass.

    Constraints:
        0 <= n <= 10^5

        Input:  n = 5       Output: [0, 1, 1, 2, 1, 2]
        Explanation: 0 -> 0, 1 -> 1, 2 -> 10, 3 -> 11, 4 -> 100, 5 -> 101
        Input:  n = 2       Output: [0, 1, 1]
        Input:  n = 0       Output: [0]

    Missing Number (LeetCode 268)
    Given an array nums containing n distinct numbers in the range [0, n], return the
    only number in the range that is missing from the array. Try to use only O(1)
    extra space and O(n) time.

    Constraints:
        n == nums.length
        1 <= n <= 10^4
        0 <= nums[i] <= n
        All the numbers of nums are unique.

        Input:  nums = [3, 0, 1]      Output: 2
        Input:  nums = [0, 1]     Output: 2
        Explanation: n = 2, so the range is [0, 2] and 2 is missing
        Input:  nums = [9, 6, 4, 2, 3, 5, 7, 0, 1]      Output: 8
        Input:  nums = [1]        Output: 0
*/

#include <iostream>
#include <vector>
using namespace std;

// A power of two has exactly one set bit, and n & (n - 1) clears the lowest set bit
bool isPowerOfTwo(int n) {
    return n > 0 && (n & (n - 1)) == 0;
}

// Brian Kernighan's trick: each step removes one set bit
int hammingWeight(unsigned int n) {
    int count = 0;
    while (n) {
        n &= n - 1;
        count++;
    }
    return count;
}

// bits[i] = bits[i / 2] + last bit of i
vector<int> countBits(int n) {
    vector<int> bits(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        bits[i] = bits[i >> 1] + (i & 1);
    }
    return bits;
}

// XOR of all indices 0..n and all values leaves only the missing number
int missingNumber(const vector<int>& nums) {
    int n = nums.size();
    int result = n;
    for (int i = 0; i < n; i++) {
        result ^= i ^ nums[i];
    }
    return result;
}

// Prints a vector as [a, b, c]
void printVector(const vector<int>& v) {
    cout << "[";
    for (int i = 0; i < (int)v.size(); i++) {
        if (i > 0) cout << ", ";
        cout << v[i];
    }
    cout << "]" << endl;
}

int main() {
    cout << boolalpha;
    cout << isPowerOfTwo(16) << endl;
    cout << isPowerOfTwo(6) << endl;
    cout << isPowerOfTwo(1) << endl;
    cout << isPowerOfTwo(-2147483647 - 1) << endl;

    cout << hammingWeight(11) << endl;
    cout << hammingWeight(128) << endl;
    cout << hammingWeight(2147483645) << endl;

    printVector(countBits(5));
    printVector(countBits(2));
    printVector(countBits(0));

    cout << missingNumber({3, 0, 1}) << endl;
    cout << missingNumber({0, 1}) << endl;
    cout << missingNumber({9, 6, 4, 2, 3, 5, 7, 0, 1}) << endl;
    cout << missingNumber({1}) << endl;
    return 0;
}
