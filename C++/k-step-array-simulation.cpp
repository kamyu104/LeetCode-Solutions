// Time:  O(n)
// Space: O(1)

// simulation, invariant
class Solution {
public:
    vector<int> simulateArray(vector<int>& nums, int k) {
        static const auto& POS_INF = numeric_limits<int>::max();
        static const auto& NEG_INF = numeric_limits<int>::min();

        const auto& get = [&](int i) {
            return i < size(nums) ? nums[i] : NEG_INF;
        };

        int prev2 = POS_INF, prev = POS_INF;
        for (int i = 0; i < size(nums); ++i) {
            const int x = nums[i];
            if (prev < x && x > get(i + 1)) {
                nums[i] += k;
            } else if (prev >= x && x <= get(i + 1)) {
                nums[i] -= k;
            } else if ((prev < x && x == get(i + 1) && get(i + 1) <= get(i + 2)) || (prev2 >= prev && prev == x && x > get(i + 1))) {
                nums[i] += k - 1;
            }
            tie(prev2, prev) = pair(prev, x);
        }
        return nums;
    }
};
