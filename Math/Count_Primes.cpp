/*
    Count Primes (LeetCode 204)

    Given an integer n, return the number of prime numbers that are strictly less
    than n. A prime number is a natural number greater than 1 whose only positive
    divisors are 1 and itself, so 0 and 1 are not prime.

    Constraints:
        0 <= n <= 5 * 10^6

    Input:  n = 10
    Output: 4
    Explanation: the primes less than 10 are 2, 3, 5, 7

    Input:  n = 0
    Output: 0

    Input:  n = 1
    Output: 0

    Input:  n = 3
    Output: 1
    Explanation: only 2 is prime and less than 3

    Input:  n = 5000000
    Output: 348513
*/

#include <iostream>
#include <vector>
using namespace std;

// Sieve of Eratosthenes: O(n log log n)
int countPrimes(int n) {
    if (n < 3) return 0;

    vector<bool> isPrime(n, true);
    isPrime[0] = isPrime[1] = false;

    for (long long i = 2; i * i < n; i++) {
        if (isPrime[i]) {
            for (long long j = i * i; j < n; j += i) {
                isPrime[j] = false;
            }
        }
    }

    int count = 0;
    for (bool p : isPrime) count += p;
    return count;
}

int main() {
    cout << countPrimes(10) << endl;
    cout << countPrimes(0) << endl;
    cout << countPrimes(1) << endl;
    cout << countPrimes(3) << endl;
    cout << countPrimes(5000000) << endl;
    return 0;
}
