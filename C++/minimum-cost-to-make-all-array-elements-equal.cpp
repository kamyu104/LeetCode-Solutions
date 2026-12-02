// Time:  O(n)
// Space: O(1)

// greedy
class Solution {
public:
    long long minCost(vector<int>& nums) {
        int64_t result = numeric_limits<int64_t>::max();
        for (int i = 0, l = 0; i < size(nums); ++i) {
            ++l;
            if (i + 1 == size(nums) || nums[i + 1] != nums[i]) {
                if (l != 1 || (0 < i && i < size(nums) - 1)) {
                    result = min(result, static_cast<int64_t>(size(nums) - l) * nums[i]);
                }
                l = 0;
            }
        }
        return result;
    }
};
