#include <iostream>
#include <vector>
using namespace std;

// Returns the prime factors of n, with repetition
vector<int> primeFactorization(int n) {
    vector<int> factors;
    for (int i = 2; i * i <= n; i++) {
        while (n % i == 0) {
            factors.push_back(i);
            n /= i;
        }
    }
    if (n > 1) factors.push_back(n);
    return factors;
}

// Returns all primes up to n using the Sieve of Eratosthenes
vector<int> sieveOfEratosthenes(int n) {
    vector<bool> isPrime(n + 1, true);
    isPrime[0] = false;
    if (n >= 1) isPrime[1] = false;

    for (int i = 2; i * i <= n; i++) {
        if (isPrime[i]) {
            for (int j = i * i; j <= n; j += i) {
                isPrime[j] = false;
            }
        }
    }

    vector<int> primes;
    for (int i = 2; i <= n; i++) {
        if (isPrime[i]) primes.push_back(i);
    }
    return primes;
}

// Returns the greatest common divisor (Euclid's algorithm)
int gcd(int a, int b) {
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

// Returns (x ^ n) % m using fast exponentiation
long long modularExponentiation(long long x, long long n, long long m) {
    if (n == 0) return 1 % m;

    long long half = modularExponentiation(x, n / 2, m);
    long long result = (half * half) % m;
    if (n % 2 == 1) result = (result * (x % m)) % m;
    return result;
}

void printVector(const vector<int>& v) {
    for (int x : v) cout << x << " ";
    cout << endl;
}

int main() {
    cout << "Prime factors of 360: ";
    printVector(primeFactorization(360));

    cout << "Primes up to 50: ";
    printVector(sieveOfEratosthenes(50));

    cout << "GCD(30, 12): " << gcd(30, 12) << endl;

    cout << "2^10 mod 1000: " << modularExponentiation(2, 10, 1000) << endl;

    return 0;
}
