/*
    nCr Modulo a Prime

    Answer several queries of C(n, r) modulo 1e9 + 7, for n up to 10^6.

    Input:  queries = (5, 2), (10, 3), (1000000, 500000)
    Output: 10
            120
            996692777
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
    return 0;
}
