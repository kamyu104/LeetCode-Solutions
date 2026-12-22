// Time:  O(n)
// Space: O(1)

// array
class Solution {
public:
    long long extremumRatioSum(vector<int>& nums) {
        int64_t result = 0;
        for (int i = 0, l = 0; i < size(nums); ++i) {
            ++l;
            if (!(i + 1 == size(nums) || nums[i + 1] != nums[i])) {
                continue;
            }
            result += (l + 1LL) * l / 2;
            l = 0;
        }
        return result;
    }
};
