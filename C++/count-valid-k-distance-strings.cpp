// Time:  O(logn)
// Space: O(1)

// combinatorics, fast exponentiation
class Solution {
public:
    int countValidStrings(int n, int k) {
        static const int MOD = 1e9 + 7;
        const auto& powmod = [](uint32_t a, uint32_t b, uint32_t mod) {
            a %= mod;
            uint64_t result = 1;
            while (b) {
                if (b & 1) {
                    result = result * a % mod;
                }
                a = uint64_t(a) * a % mod;
                b >>= 1;
            }
            return result;
        };

        return (powmod(26, k, MOD) * powmod(25, n - k, MOD)) % MOD;
    }
};
