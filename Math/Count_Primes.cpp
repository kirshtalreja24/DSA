/*
    Count Primes (LeetCode 204)

    Return the number of prime numbers that are strictly less than n.

    Input:  n = 10
    Output: 4
    (the primes are 2, 3, 5, 7)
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
    return 0;
}
