// Time:  O(n)
// Space: O(1)

// dp
class Solution {
public:
    long long minCost(vector<int>& nums) {
        static const auto& INF = numeric_limits<int64_t>::max();

        vector<int64_t> dp = {0, INF};
        for (int i = 1; i + 1 < size(nums); ++i) {
            tie(dp[0], dp[1]) = pair(min(dp[0], dp[1] != INF ? dp[1] + nums[i] : INF), min(dp[1], dp[0] + nums[i]));
        }
        return dp[0] + (nums.front() + nums.back());
    }
};
