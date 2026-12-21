// Time:  precompute: O(MAX_NUM)
//        runtime:    O(log(MAX_NUM) + n * min(d, r / logr))
// Space: O(MAX_NUM)

// number theory, binary search, dp
const auto& linear_sieve_of_eratosthenes = [](int n) {  // Time: O(n), Space: O(n)
    vector<int> spf(n + 1, -1);
    vector<int> primes;
    for (int i = 2; i <= n; ++i) {
        if (spf[i] == -1) {
            spf[i] = i;
            primes.emplace_back(i);
        }
        for (const auto& p : primes) {
            if (i * p > n || p > spf[i]) {
                break;
            }
            spf[i * p] = p;
        }
    }
    return pair(primes, spf);
};

const int MAX_N = 1e7;
const auto& [PRIMES, SPF] = linear_sieve_of_eratosthenes(MAX_N);
class Solution {
public:
    int longestGoodSubsequence(vector<int>& nums) {
        const auto& [mn, mx] = ranges::minmax(nums);
        const auto& i = distance(begin(PRIMES), ranges::upper_bound(PRIMES, mx - mn));
        unordered_map<int, int> dp;
        for (const auto& x : nums) {
            int cnt = 0;
            if (size(dp) < 2 * i) {
                for (const auto& [v, c] : dp) {
                    if (SPF[abs(x - v)] == abs(x - v)) {
                        cnt = max(cnt, c);
                    }
                }
            } else {
                for (int j = 0; j < i; ++j) {
                    for (const auto& s : {1, -1}) {
                        if (dp.count(x + s * PRIMES[j]) && dp[(x + s * PRIMES[j])]) {
                            cnt = max(cnt, dp[(x + s * PRIMES[j])]);
                        }
                    }
                }
            }
            dp[x] = max(dp[x], cnt + 1);
        }
        return ranges::max(dp | views::values);
    }
};
