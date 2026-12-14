/*
    bitset and GCC Bit Functions

    std::bitset stores a fixed number of bits with fast bitwise operations.
    The __builtin functions count bits in a single integer.
*/

#include <iostream>
#include <bitset>
#include <string>
using namespace std;

int main() {
    cout << "--- bitset ---\n";

    bitset<8> a(string("10110010"));
    bitset<8> b(13);  // 00001101

    cout << "a = " << a << ", b = " << b << endl;
    cout << "a & b = " << (a & b) << endl;
    cout << "a | b = " << (a | b) << endl;
    cout << "a ^ b = " << (a ^ b) << endl;
    cout << "~a    = " << (~a) << endl;
    cout << "a << 2 = " << (a << 2) << endl;

    cout << "set bits in a: " << a.count() << " of " << a.size() << endl;
    cout << "bit 1 of a: " << a[1] << ", test(0): " << a.test(0) << endl;

    a.set(0);
    a.reset(7);
    a.flip(3);
    cout << "after set(0), reset(7), flip(3): " << a << endl;
    cout << "as a number: " << a.to_ulong() << endl;
    cout << "any: " << a.any() << ", none: " << a.none() << ", all: " << a.all() << endl;

    cout << "\n--- __builtin bit functions (GCC) ---\n";

    unsigned int x = 40;  // 101000
    cout << "x = " << x << " = " << bitset<8>(x) << endl;
    cout << "popcount (set bits): " << __builtin_popcount(x) << endl;
    cout << "trailing zeros: " << __builtin_ctz(x) << endl;
    cout << "leading zeros (32-bit): " << __builtin_clz(x) << endl;
    cout << "parity (1 if odd number of set bits): " << __builtin_parity(x) << endl;
    cout << "popcount of a long long: " << __builtin_popcountll((1LL << 40) - 1) << endl;

    return 0;
}
