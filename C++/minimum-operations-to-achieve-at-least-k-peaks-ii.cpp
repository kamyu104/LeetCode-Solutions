// Time:  O(n * k^3)
// Space: O(n * k)

// dp
class Solution {
public:
    int minOperations(vector<int>& nums, int k) {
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
        vector<vector<int>> dp;
        for (int i = 0; i < size(nums); ++i) {
            int a = 0, b = 0;
            vector<int> curr = {b};
            for (int j = 0; j < k; ++j) {
                const auto& x = (i + 2 * j + 1) % size(nums);
                for (const auto& y : {((x - 1) + size(nums)) % size(nums), (x + 1) % size(nums)}) {
                    tie(a, b) = pair(b, b + max(max((nums[y] + 1) - nums[x], 0) - (b - a), 0));
                }
                curr.emplace_back(b);
            }
            dp.emplace_back(move(curr));
        }
        int result = numeric_limits<int>::max();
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
