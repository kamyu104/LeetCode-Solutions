// Time:  O(n)
// Space: O(1)

// constructive algorithms
class Solution {
public:
    vector<int> rearrangeArray(vector<int>& nums, long long k) {
        int i = distance(cbegin(nums), min_element(cbegin(nums), cend(nums)));
        swap(nums[0], nums[i]);
        i = distance(cbegin(nums), max_element(cbegin(nums), cend(nums)));
        swap(nums.back(), nums[i]);
        for (int i = 0; i < size(nums); ++i) {
            k -= nums[i];
            if (k) {
                continue;
            }
            if (i == size(nums) - 1 || nums[0] == nums.back()) {
                return {};
            }
            if (nums[i] == nums.back()) {
                swap(nums[0], nums.back());
            } else {
                swap(nums[i], nums.back());
            }
            break;
        }
        return nums;
    }
};
