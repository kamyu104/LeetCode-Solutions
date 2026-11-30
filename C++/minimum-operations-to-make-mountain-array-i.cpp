// Time:  O(nlogn)
// Space: O(n)

// heap, slope trick
class Solution {
public:
    int minOperations(vector<int>& nums) {
        const auto& slope_trick = [](const auto& a) {
            vector<pair<int, int>> result;
            result.reserve(size(a));
            priority_queue<int> max_heap;
            int cost = 0;
            for (const auto& [i, x] : views::enumerate(a)) {
                int y = x - i;
                if (y - 1 < 0) {
                    cost -= y - 1;
                    y = 1;
                } else {
                    max_heap.emplace(y);
                }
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
        int result = numeric_limits<int>::max();
        for (int i = 1; i + 1 < size(nums); ++i) {
            result = min(result, left[i].first + right[size(nums) - 1 - i].first - (min(left[i].second, right[size(nums) - 1 - i].second) - nums[i]));
        }
        return result;
    }
};
