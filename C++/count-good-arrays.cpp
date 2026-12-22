// Time:  O(n * r), r = max(nums)
// Space: O(r)

// dp
class Solution {
public:
    int countGoodArrays(vector<int>& nums) {
        static const int MOD = 1e9 + 7;

        vector<int64_t> dp(nums[0] + 2, 1);
        dp[0] = dp.back() = 0;
        for (int i = 1; i < size(nums); ++i) {
            int x = nums[i];
            if (!(x + 1 < size(dp))) {
                x = size(dp) - 1;
                dp.emplace_back(0);
            }
            vector<int64_t> new_dp(x + 2);
            for (int j = 1; j <= x; ++j) {
                new_dp[j] = (dp[j - 1] + dp[j] + dp[j + 1]) % MOD;
            }
            dp = move(new_dp);
        }
        return accumulate(cbegin(dp), cend(dp), 0, [](const auto& accu, const auto& x) {
            return (accu + x) % MOD;
        });
    }
};
