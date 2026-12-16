// Time:  O(n^3 * r / 64)
// Space: O(n^2 * r / 64)

// dp, bitmasks
class Solution {
public:
    int longestMirrorSubsequence(vector<int>& nums) {
        static const int MAX_N = 50;
        static const int MAX_NUMS = 40;
        static const int MAX_TOTAL = (MAX_N / 2) * MAX_NUMS;

        const int mn = ranges::min(nums);
        for (auto& x : nums) {
            x -= mn;
        }
        vector<bitset<MAX_TOTAL + 1>> left(size(nums)), right(size(nums));
        for (int i = 0; i < size(nums); ++i) {
            left[i][0] = right[i][0] = 1;
        }
        int result = 1;
        for (int l = 1; 2 * l <= size(nums); ++l) {
            const int remain = size(nums) - 2 * l;
            for (int i = 0; i <= remain; ++i) {
                left[i] = (i - 1 >= 0 ? left[i - 1] : 0) | (left[i] << nums[(l - 1) + i]);
                right[i] = (i - 1 >= 0 ? right[i - 1] : 0) | (right[i] << nums[size(nums) - (l + i)]);
            }
            for (int i = 0; i <= remain; ++i) {
                if ((left[i] & right[remain - i]).any()) {
                    result = 2 * l;
                    break;
                }
            }
            for (int i = 0; i <= remain - 1; ++i) {
                if ((left[i] & right[(remain - 1) - i]).any()) {
                    result = 2 * l + 1;
                    break;
                }
            }
        }
        return result;
    }
};

// Time:  O(n^3 * r / 64)
// Space: O(n^3 * r / 64)
// prefix sum, dp, bitmasks
class Solution2 {
public:
    int longestMirrorSubsequence(vector<int>& nums) {
        static const int MAX_N = 50;
        static const int MAX_NUMS = 40;
        static const int MAX_TOTAL = MAX_N * MAX_NUMS;

        const int mn = ranges::min(nums);
        for (auto& x : nums) {
            x -= mn;
        }
        const auto& total = accumulate(cbegin(nums), cend(nums), 0);
        const auto& count = [&](const auto& x) -> int {
            return size(nums) - x._Find_first() / (total + 1);
        };

        vector<bitset<MAX_N * (MAX_TOTAL + 1) + 1>> right(size(nums) + 1);
        right.back()[size(nums) * (total + 1)] = 1;
        for (int i = size(nums) - 1; i >= 0; --i) {
            right[i] = right[i + 1] | (right[i + 1] >> ((total + 1) - nums[i]));
        }
        bitset<MAX_N * (MAX_TOTAL + 1) + 1> left;
        left[size(nums) * (total + 1)] = 1;
        int result = 1;
        for (int i = 0; i < size(nums); ++i) {
            const auto& even = count(left & right[i]);
            const auto& odd = count(left & right[i + 1]);
            result = max({result, 2 * even, 2 * odd + 1});
            left |= left >> ((total + 1) - nums[i]);
        }
        return result;
    }
};


// Time:  O(n^3 * r / 64)
// Space: O(n^3 * r / 64)
// prefix sum, dp, bitmasks
class Solution3 {
public:
    int longestMirrorSubsequence(vector<int>& nums) {
        const int mn = ranges::min(nums);
        for (auto& x : nums) {
            x -= mn;
        }
        const auto& total = accumulate(cbegin(nums), cend(nums), 0);
        vector<vector<uint64_t>> right(size(nums) + 1, vector<uint64_t>(total + 1));
        right[size(nums)][0] = 1;
        for (int i = size(nums) - 1; i >= 0; --i) {
            right[i] = right[i + 1];
            for (int j = total; j >= nums[i]; --j) {
                right[i][j] |= right[i][j - nums[i]] << 1;
            }
        }
        vector<uint64_t> left(total + 1);
        left[0] = 1;
        int result = 1;
        for (int i = 0; i < size(nums); ++i) {
            uint64_t even = 0, odd = 0;
            for (int j = 0; j <= total; ++j) {
                even |= left[j] & right[i][j];
                odd |= left[j] & right[i + 1][j];
            }
            result = max({result, 2 * (bit_width(even) - 1), 2 * (bit_width(odd) - 1) + 1});
            for (int j = total; j >= nums[i]; --j) {
                left[j] |= left[j - nums[i]] << 1;
            }
        }
        return result;
    }
};
