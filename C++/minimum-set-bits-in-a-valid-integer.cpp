// Time:  O(n + rlogr / 64)
// Space: O(n + r / 64)

// prefix sum, bitmasks, dp
class Solution {
public:
    int minSetBits(vector<int>& nums, int k) {
        static vector<uint64_t> MASKS = {
            0x5555555555555555ULL, 0x3333333333333333ULL, 0x0F0F0F0F0F0F0F0FULL,
            0x00FF00FF00FF00FFULL, 0x0000FFFF0000FFFFULL, 0x00000000FFFFFFFFULL
        };

        vector<int> prefix(size(nums));
        for (int i = 0; i < size(nums); ++i) {
            prefix[i] = (i - 1 < 0 || i % k == 0) ? nums[i] : nums[i] & prefix[i - 1];
        }
        vector<int> suffix(size(nums));
        for (int i = size(nums) - 1; i >= 0; --i) {
            suffix[i] = (i + 1 == size(nums) || (i + 1) % k == 0) ? nums[i] : nums[i] & suffix[i + 1];
        }
        vector<int> xs;
        for (int i = 0; i + (k - 1) < size(nums); ++i) {
            xs.emplace_back(suffix[i] & prefix[i + (k - 1)]);
        }
        if (ranges::contains(xs, 0)) {
            return -1;
        }
        const auto& l = bit_width(static_cast<uint32_t>(ranges::max(xs)));
        vector<uint64_t> dp(max(1, (1 << l) >> size(MASKS)));
        for (const auto& x : xs) {
            dp[x >> size(MASKS)] |= 1ULL << (x & ((1 << size(MASKS)) - 1));
        }
        for (int i = 0; i < l; ++i) {
            if (i < size(MASKS)) {
                for (auto& x : dp) {
                    x |= (x & MASKS[i]) << (1 << i);
                }
                continue;
            }
            for (int mask = 0; mask < size(dp); ++mask) {
                if (mask & (1 << (i - size(MASKS)))) {
                    dp[mask] |= dp[mask ^ (1 << (i - size(MASKS)))];
                }
            }
        }
        vector<int> cnt(1 << l);
        for (int mask = 1; mask < size(cnt); ++mask) {
            cnt[mask] = cnt[mask >> 1] + (mask & 1);
        }
        int result = l;
        for (int y = 1; y < (1 << l); ++y) {
            if (!(dp[(((1 << l) - 1) ^ y) >> size(MASKS)] & (1ULL << ((((1 << l) - 1) ^ y) & ((1 << size(MASKS)) - 1))))) {
                result = min(result, cnt[y]);
            }
        }
        return result;
    }
};

// Time:  O(n + rlogr)
// Space: O(n + r)
// prefix sum, bitmasks, dp
class Solution2 {
public:
    int minSetBits(vector<int>& nums, int k) {
        vector<int> prefix(size(nums));
        for (int i = 0; i < size(nums); ++i) {
            prefix[i] = (i - 1 < 0 || i % k == 0) ? nums[i] : nums[i] & prefix[i - 1];
        }
        vector<int> suffix(size(nums));
        for (int i = size(nums) - 1; i >= 0; --i) {
            suffix[i] = (i + 1 == size(nums) || (i + 1) % k == 0) ? nums[i] : nums[i] & suffix[i + 1];
        }
        vector<int> xs;
        for (int i = 0; i + (k - 1) < size(nums); ++i) {
            xs.emplace_back(suffix[i] & prefix[i + (k - 1)]);
        }
        if (ranges::contains(xs, 0)) {
            return -1;
        }
        const auto& l = bit_width(static_cast<uint32_t>(ranges::max(xs)));
        vector<char> dp(1 << l);
        for (const auto& x : xs) {
            dp[x] = true;
        }
        for (int i = 0; i < l; ++i) {
            for (int mask = 0; mask < (1 << l); ++mask) {
                if ((mask & (1 << i)) && dp[mask ^ (1 << i)]) {
                    dp[mask] = true;
                }
            }
        }
        vector<int> cnt(1 << l);
        for (int mask = 1; mask < size(cnt); ++mask) {
            cnt[mask] = cnt[mask >> 1] + (mask & 1);
        }
        int result = l;
        for (int y = 1; y < (1 << l); ++y) {
            if (!dp[((1 << l) - 1) ^ y]) {
                result = min(result, cnt[y]);
            }
        }
        return result;
    }
};
