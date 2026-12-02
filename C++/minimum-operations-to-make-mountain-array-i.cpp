// Time:  O(nlogn)
// Space: O(n)

// dp, heap, slope trick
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
                }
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
        int result = numeric_limits<int>::max();
        for (int i = 1; i + 1 < size(nums); ++i) {
            result = min(result, left[i].first + right[size(nums) - 1 - i].first - (min(left[i].second, right[size(nums) - 1 - i].second) - nums[i]));
        }
        return result;
    }
};

// Time:  O(n * r)
// Space: O(n * r)
// dp
class Solution2 {
public:
    int minOperations(vector<int>& nums) {
        static const int INF = numeric_limits<int>::max();

        const auto& mx = ranges::max(nums) + (size(nums) - 2);
        const auto& f = [&](const auto& a) {
            vector<vector<int>> dp;
            dp.reserve(size(a));
            vector<int> prev(mx + 1);
            for (const auto& x : a) {
                vector<int> curr(mx + 1, INF);
                auto mn = prev[0];
                for (int y = 1; y < size(curr); ++y) {
                    if (mn != INF) {
                        curr[y] = mn + abs(y - x);
                    }
                    mn = min(mn, prev[y]);
                }
                dp.emplace_back(curr);
                prev = move(curr);
            }
            return dp;
        };

        if (size(nums) < 3) {
            return -1;
        }
        const auto& left = f(nums);
        const auto& right = f(nums | views::reverse);
        int result = INF;
        for (int i = 1; i + 1 < size(nums); ++i) {
            for (int x = 1; x < size(left[i]); ++x) {
                if (left[i][x] != INF && right[size(nums) - 1 - i][x] != INF) {
                    result = min(result, left[i][x] + right[size(nums) - 1 - i][x] - abs(nums[i] - x));
                }
            }
        }
        return result;
    }
};
