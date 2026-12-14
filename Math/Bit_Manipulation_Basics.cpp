/*
    Bit Manipulation Basics

    Power of Two (LeetCode 231): return true if n is a power of two.
        Input:  n = 16      Output: true
        Input:  n = 6       Output: false

    Number of 1 Bits (LeetCode 191): return the number of set bits in n.
        Input:  n = 11 (binary 1011)      Output: 3

    Counting Bits (LeetCode 338): for every i in [0, n], return the number of set bits in i.
        Input:  n = 5       Output: [0, 1, 1, 2, 1, 2]

    Missing Number (LeetCode 268): the array holds n distinct numbers from [0, n]; return the missing one.
        Input:  nums = [3, 0, 1]      Output: 2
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

int main() {
    cout << boolalpha;
    cout << isPowerOfTwo(16) << endl;
    cout << isPowerOfTwo(6) << endl;

    cout << hammingWeight(11) << endl;

    for (int x : countBits(5)) cout << x << " ";
    cout << endl;

    cout << missingNumber({3, 0, 1}) << endl;
    return 0;
}
