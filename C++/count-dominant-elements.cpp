// Time:  O(n)
// Space: o(1)

// array
class Solution {
public:
    int countDominantElements(vector<int>& nums) {
        int result = 0;
        for (int i = 0; i < size(nums); ++i) {
            if ((i - 1 >= 0 ? nums[i] - nums[i - 1] : 0) + (i + 1 < size(nums) ? nums[i] - nums[i + 1] : 0) >= 0) {
                ++result;
            }
        }
        return result;
    }
};
