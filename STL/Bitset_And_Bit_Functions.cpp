/*
    bitset and GCC Bit Functions

    std::bitset stores a fixed number of bits with fast bitwise operations.
    The __builtin functions count bits in a single integer.

    bitset<N> (N must be a compile-time constant, bit 0 is the rightmost bit)
        bitset<N> b(number) / b(string("1010"))  build from a number or a 0/1 string, O(N)
                                                  the string must contain only '0' and '1', or invalid_argument is thrown
        &, |, ^, ~, <<, >>                        bitwise operations on all bits, O(N / word size)
                                                  shifts drop bits that fall off the end, they do not wrap around
        b[i]                                      read or write bit i, O(1), no bounds check
        b.test(i)                                 read bit i, O(1), throws out_of_range if i >= N
        b.set() / b.set(i) / b.set(i, v)          set all bits, bit i, or bit i to v, O(N) or O(1)
        b.reset() / b.reset(i)                    clear all bits or bit i
        b.flip() / b.flip(i)                      toggle all bits or bit i
        b.count()                                 number of set bits, O(N / word size)
        b.size()                                  N
        b.any() / b.none() / b.all()              at least one set / no bits set / every bit set
        b.to_ulong() / b.to_ullong()              value as a number, throws overflow_error if it does not fit
        b.to_string()                             bits as a "0101" string, most significant bit first
        ==, !=                                    compare two bitsets of the same size

    GCC builtins (argument is unsigned int, use the ll versions for long long)
        __builtin_popcount(x)     number of set bits, O(1)
        __builtin_ctz(x)          trailing zeros = index of the lowest set bit, undefined for x = 0
        __builtin_clz(x)          leading zeros in a 32-bit value, undefined for x = 0
                                  31 - __builtin_clz(x) is floor(log2(x)), the index of the highest set bit
        __builtin_parity(x)       1 if the number of set bits is odd, else 0
        __builtin_popcountll, __builtin_ctzll, __builtin_clzll   64-bit versions
                                  passing a long long to the 32-bit version silently truncates it

    Common tricks
        x & (x - 1)    clears the lowest set bit, is 0 when x is a power of two (check x > 0 too)
        x & (-x)       keeps only the lowest set bit

    Output:
    --- bitset ---
    a = 10110010, b = 00001101
    a & b = 00000000
    a | b = 10111111
    a ^ b = 10111111
    ~a    = 01001101
    a << 2 = 11001000
    a >> 3 = 00010110
    set bits in a: 4 of 8
    bit 1 of a: 1, test(0): 0
    after set(0), reset(7), flip(3): 00111011
    as a number: 59
    as a string: 00111011
    any: 1, none: 0, all: 0

    --- edge cases ---
    empty: 00000000 any: 0, none: 1, count: 0
    full:  11111111 all: 1, count: 8, value: 255
    full << 4 = 11110000 (bits are dropped, not rotated)
    bitset<4>(29) = 1101 (only the low 4 bits are kept)
    set(2, 0) then set(1): 00000010
    bitset<8>("10110010") == a before changes: 1
    test(8) on bitset<8>: out_of_range
    bitset<8>("10a1"): invalid_argument

    --- __builtin bit functions (GCC) ---
    x = 40 = 00101000
    popcount (set bits): 2
    trailing zeros: 3
    leading zeros (32-bit): 26
    highest set bit index: 5
    parity (1 if odd number of set bits): 0
    popcount of a long long: 40

    --- more inputs ---
    x = 1: popcount 1, ctz 0, clz 31, parity 1
    x = 7: popcount 3, ctz 0, clz 29, parity 1
    x = 4294967295: popcount 32, ctz 0, clz 0, parity 0
    x = 2147483648: popcount 1, ctz 31, clz 0, parity 1
    popcount(0) = 0, ctz and clz of 0 are undefined
    ctzll(1LL << 40) = 40, clzll(1LL << 40) = 23

    --- common tricks ---
    16 is a power of two: 1
    18 is a power of two: 0
    lowest set bit of 12: 4
    12 with lowest set bit cleared: 8
*/

#include <iostream>
#include <bitset>
#include <string>
#include <stdexcept>
using namespace std;

// Prints the bit counts of one value, x must not be 0
void showBits(unsigned int x) {
    cout << "x = " << x << ": popcount " << __builtin_popcount(x) << ", ctz " << __builtin_ctz(x)
         << ", clz " << __builtin_clz(x) << ", parity " << __builtin_parity(x) << endl;
}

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
    cout << "a >> 3 = " << (a >> 3) << endl;

    cout << "set bits in a: " << a.count() << " of " << a.size() << endl;
    cout << "bit 1 of a: " << a[1] << ", test(0): " << a.test(0) << endl;

    bitset<8> original = a;
    a.set(0);
    a.reset(7);
    a.flip(3);
    cout << "after set(0), reset(7), flip(3): " << a << endl;
    cout << "as a number: " << a.to_ulong() << endl;
    cout << "as a string: " << a.to_string() << endl;
    cout << "any: " << a.any() << ", none: " << a.none() << ", all: " << a.all() << endl;

    cout << "\n--- edge cases ---\n";
    bitset<8> empty;
    cout << "empty: " << empty << " any: " << empty.any() << ", none: " << empty.none()
         << ", count: " << empty.count() << endl;

    bitset<8> full;
    full.set();
    cout << "full:  " << full << " all: " << full.all() << ", count: " << full.count()
         << ", value: " << full.to_ulong() << endl;
    cout << "full << 4 = " << (full << 4) << " (bits are dropped, not rotated)" << endl;
    cout << "bitset<4>(29) = " << bitset<4>(29) << " (only the low 4 bits are kept)" << endl;

    bitset<8> c(6);
    c.set(2, 0);
    c.set(1);
    cout << "set(2, 0) then set(1): " << c << endl;
    cout << "bitset<8>(\"10110010\") == a before changes: " << (bitset<8>(string("10110010")) == original) << endl;

    try {
        a.test(8);
    } catch (const out_of_range&) {
        cout << "test(8) on bitset<8>: out_of_range" << endl;
    }
    try {
        bitset<8> bad(string("10a1"));
    } catch (const invalid_argument&) {
        cout << "bitset<8>(\"10a1\"): invalid_argument" << endl;
    }

    cout << "\n--- __builtin bit functions (GCC) ---\n";

    unsigned int x = 40;  // 101000
    cout << "x = " << x << " = " << bitset<8>(x) << endl;
    cout << "popcount (set bits): " << __builtin_popcount(x) << endl;
    cout << "trailing zeros: " << __builtin_ctz(x) << endl;
    cout << "leading zeros (32-bit): " << __builtin_clz(x) << endl;
    cout << "highest set bit index: " << 31 - __builtin_clz(x) << endl;
    cout << "parity (1 if odd number of set bits): " << __builtin_parity(x) << endl;
    cout << "popcount of a long long: " << __builtin_popcountll((1LL << 40) - 1) << endl;

    cout << "\n--- more inputs ---\n";
    showBits(1);
    showBits(7);
    showBits(4294967295u);
    showBits(1u << 31);
    cout << "popcount(0) = " << __builtin_popcount(0) << ", ctz and clz of 0 are undefined" << endl;
    cout << "ctzll(1LL << 40) = " << __builtin_ctzll(1LL << 40) << ", clzll(1LL << 40) = " << __builtin_clzll(1LL << 40) << endl;

    cout << "\n--- common tricks ---\n";
    for (int n : {16, 18}) cout << n << " is a power of two: " << (n > 0 && (n & (n - 1)) == 0) << endl;
    cout << "lowest set bit of 12: " << (12 & -12) << endl;
    cout << "12 with lowest set bit cleared: " << (12 & 11) << endl;

    return 0;
}
