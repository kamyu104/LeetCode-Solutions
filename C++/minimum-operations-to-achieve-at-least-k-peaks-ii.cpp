// Time:  O(n * k^3)
// Space: O(n * k)

// dp
class Solution {
public:
    int minOperations(vector<int>& nums, int k) {
        static const auto& INF = numeric_limits<int>::max();

        if (2 * k > size(nums)) {
            return -1;
        }
        int total = 0;
        for (int i = 0; i < size(nums); ++i) {
            total += nums[((i - 1) + size(nums)) % size(nums)]  < nums[i] && nums[i] > nums[(i + 1) % size(nums)];
        }
        if (total >= k) {
            return 0;
        }
        if (2 * k == size(nums)) {  // Time: O(n), Space: O(1), optional to speed up performance
            const auto& cost = [&](int i, int p) {
                return max((i % 2 == p ? nums[(i + 1) % size(nums)] - nums[i] : nums[i] - nums[(i + 1) % size(nums)]) + 1, 0);
            };
            const auto& f = [&](int l, int r, int p) {
                int prev = 0, curr = 0;
                for (int i = l; i < r; ++i) {
                    tie(prev, curr) = pair(curr, curr + max(cost(i, p) - (curr - prev), 0));
                }
                return curr;
            };
            int result = INF;
            for (int p = 0; p < 2; ++p) {
                result = min(result, max(f(0, size(nums) - 1, p), f(1, size(nums) - 2, p) + cost(size(nums) - 1, p)));
            }
            return result;
        }
        vector<vector<int>> dp;
        for (int i = 0; i < size(nums); ++i) {
            int prev = 0, curr = 0;
            vector<int> tmp = {curr};
            for (int j = 0; j < k; ++j) {
                const auto& x = (i + 2 * j + 1) % size(nums);
                for (const auto& y : {((x - 1) + size(nums)) % size(nums), (x + 1) % size(nums)}) {
                    tie(prev, curr) = pair(curr, curr + max(max((nums[y] + 1) - nums[x], 0) - (curr - prev), 0));
                }
                tmp.emplace_back(curr);
            }
            dp.emplace_back(move(tmp));
        }
        int result = INF;
        for (int i = 0; i < min(static_cast<int>(size(nums)), 2 * k + 1); ++i) {
            vector<int> dp2 = dp[i];
            for (int j = i + 1; j < i + size(nums) - 2 * k; ++j) {
                for (int x = k; x >= 1; --x) {
                    for (int y = 0; y < x; ++y) {
                        dp2[x] = min(dp2[x], dp2[y] + dp[(j + 2 * y) % size(nums)][x - y]);
                    }
                }
            }
            result = min(result, dp2[k]);
        }
        return result;
    }
};
