#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1e9 + 7;
const long long p = 31;

//We used fast exponentiation(binary exponentiation) here instead of 
//calculating each exponentiaion we accumulated and then calculated a
long long modinv(long long a, long long m) {
    long long result = 1;      // will accumulate the answer
    long long power = m - 2;   // we want a^(m-2)
    a %= m;                    // reduce a first

    while (power) {
        if (power & 1)              // if current bit is 1
            result = result * a % m; //   multiply result by current a

        a = a * a % m;  // square a  (a → a^2 → a^4 → a^8 ...)
        power >>= 1;    // move to next bit
    }
    return result;
}
int main() {
    string s = "abcabc";
    int n = s.size();

    // --- Precompute powers of p ---
    vector<long long> pw(n + 1);
    pw[0] = 1;
    for (int i = 1; i <= n; i++)
        pw[i] = pw[i-1] * p % MOD;

    // --- Precompute prefix hashes ---
    // H[i] = hash of s[0..i-1]
    // s[i] contributes (s[i]-'a'+1) * p^i
    vector<long long> H(n + 1, 0);
    for (int i = 0; i < n; i++)
        H[i+1] = (H[i] + (s[i] - 'a' + 1) * pw[i]) % MOD;

    // --- Precompute inverse powers of p ---
    long long inv_p = modinv(p, MOD);
    vector<long long> inv_pw(n + 1);
    inv_pw[0] = 1;
    for (int i = 1; i <= n; i++)
        inv_pw[i] = inv_pw[i-1] * inv_p % MOD;

    // --- Normalized hash of s[i .. i+len-1] ---
    // Multiply raw hash by p^(-i) to remove positional offset
    auto norm_hash = [&](int i, int len) -> long long {
        long long raw = (H[i + len] - H[i] + MOD) % MOD;
        return raw * inv_pw[i] % MOD;
    };

    // --- Demo ---
    // Compare "abc" at position 0 vs "abc" at position 3
    long long h1 = norm_hash(0, 3);
    long long h2 = norm_hash(3, 3);
    cout << "norm_hash(0,3) = " << h1 << "\n";
    cout << "norm_hash(3,3) = " << h2 << "\n";
    cout << "\"abc\" == \"abc\" ? " << (h1 == h2 ? "YES" : "NO") << "\n\n";

    // Compare "abc" at position 0 vs "bca" at position 1
    long long h3 = norm_hash(0, 3);
    long long h4 = norm_hash(1, 3);
    cout << "norm_hash(0,3) = " << h3 << "\n";
    cout << "norm_hash(1,3) = " << h4 << "\n";
    cout << "\"abc\" == \"bca\" ? " << (h3 == h4 ? "YES" : "NO") << "\n";

    return 0;
}