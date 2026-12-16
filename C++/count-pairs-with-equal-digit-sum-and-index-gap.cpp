// Time:  O(n)
// Space: O(9 * logr) = O(1)

// freq table
class Solution {
public:
    long long countPairs(vector<int>& nums, int d) {
        const auto& f = [](int x) {
            int result = 0;
            for (; x; x /= 10) {
                result += x % 10;
            }
            return result;
        };

        for (auto& x : nums) {
            x = f(x);
        }
        int64_t result = 0;
        vector<int> cnt(ranges::max(nums) + 1);
        for (int i = d; i < size(nums); ++i) {
            ++cnt[nums[i - d]];
            result += cnt[nums[i]];
        }
        return result;
    }
};
