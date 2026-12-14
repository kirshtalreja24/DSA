/*
    nCr Modulo a Prime

    Given several queries (n, r), return for each one the binomial coefficient
    C(n, r) = n! / (r! * (n - r)!), the number of ways to choose r items out of n,
    modulo the prime p = 10^9 + 7. If r < 0 or r > n, the answer is 0, and C(n, 0) = 1.
    Since the values of n are large and there are many queries, precompute factorials
    and inverse factorials once, then answer each query in O(1).

    Constraints:
        0 <= n <= 10^6
        0 <= r <= 10^6
        1 <= number of queries <= 10^5
        p = 10^9 + 7 (a prime, so every factorial below p has a modular inverse)

    Input:  queries = (5, 2), (10, 3), (1000000, 500000), (0, 0), (4, 7), (1000000, 1)
    Output: 10
            120
            996692777
            1
            0
            1000000
    Explanation: C(0, 0) = 1 (one way to choose nothing), C(4, 7) = 0 since r > n,
                 C(1000000, 1) = 1000000 which is already less than p
*/

#include <iostream>
#include <vector>
using namespace std;

const long long MOD = 1000000007;
const int MAXN = 1000000;

vector<long long> fact(MAXN + 1), invFact(MAXN + 1);

long long power(long long base, long long exp) {
    long long result = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp & 1) result = result * base % MOD;
        base = base * base % MOD;
        exp >>= 1;
    }
    return result;
}

// Precomputes factorials and their inverses, using Fermat's little theorem: a^(p-2) = a^(-1) mod p
void precompute() {
    fact[0] = 1;
    for (int i = 1; i <= MAXN; i++) {
        fact[i] = fact[i - 1] * i % MOD;
    }

    invFact[MAXN] = power(fact[MAXN], MOD - 2);
    for (int i = MAXN; i > 0; i--) {
        invFact[i - 1] = invFact[i] * i % MOD;
    }
}

// C(n, r) = n! / (r! * (n - r)!) in O(1) after precomputation
long long nCr(int n, int r) {
    if (r < 0 || r > n) return 0;
    return fact[n] * invFact[r] % MOD * invFact[n - r] % MOD;
}

int main() {
    precompute();

    cout << nCr(5, 2) << endl;
    cout << nCr(10, 3) << endl;
    cout << nCr(1000000, 500000) << endl;
    cout << nCr(0, 0) << endl;
    cout << nCr(4, 7) << endl;
    cout << nCr(1000000, 1) << endl;
    return 0;
}
