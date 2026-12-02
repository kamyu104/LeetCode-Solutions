// Time:  O(nlogn)
// Space: O(n)

// dp, heap, slope trick
class Solution {
public:
    long long minOperations(vector<int>& nums) {
        const auto& slope_trick = [](const auto& a) {
            vector<pair<int64_t, int>> result;
            result.reserve(size(a));
            priority_queue<int> max_heap;
            int64_t cost = 0;
            for (const auto& [i, x] : views::enumerate(a)) {
                const auto& y = x - i;
                max_heap.emplace(y);
                max_heap.emplace(y);
                const auto mx = max_heap.top(); max_heap.pop();
                cost += mx - y;
                result.emplace_back(cost, mx + i);
            }
            return result;
        };

        if (size(nums) < 3) {
            return -1;
        }
        const auto& left = slope_trick(nums);
        const auto& right = slope_trick(nums | views::reverse);
        int64_t result = numeric_limits<int64_t>::max();
        for (int i = 1; i + 1 < size(nums); ++i) {
            result = min(result, left[i].first + right[size(nums) - 1 - i].first - (min(left[i].second, right[size(nums) - 1 - i].second) - nums[i]));
        }
        return result;
    }
};
