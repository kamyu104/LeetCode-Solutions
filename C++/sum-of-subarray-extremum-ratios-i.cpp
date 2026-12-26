// Time:  O(nlogn)
// Space: O(n)

// prefix sum, binary search, stack
class Solution {
public:
    double extremumRatioSum(vector<int>& nums) {
        static double INF = numeric_limits<double>::infinity();
        using T = tuple<int, double, double>;

        const auto& prefix = [](const auto& stk, int i) {
            if (!i) {
                return 0.0;
            }
            const auto& [idx, x, total] = *ranges::lower_bound(stk, i, {}, [](const auto& t) {
                return get<0>(t);
            });
            return total - (idx - i) * x;
        };

        const auto& update = [&](auto& stk1, const auto& stk2, int r, double x) {
            double diff = 0.0;
            while (get<1>(stk1.back()) <= x) {
                const auto [right, prev, _] = stk1.back(); stk1.pop_back();
                diff += (x - prev) * (prefix(stk2, right) - prefix(stk2, get<0>(stk1.back())));
            }
            auto [left, _, total] = stk1.back();
            stk1.emplace_back(r + 1, x, total + ((r + 1) - left) * x);
            return diff;
        };

        vector<T> mxs{{0, INF, 0.0}}, mns{{0, INF, 0.0}};
        mxs.reserve(size(nums) + 1);
        mns.reserve(size(nums) + 1);
        double result = 0.0, curr = 0.0;
        for (const auto& [r, x] : nums | views::enumerate) {
            curr += 1;
            curr += update(mxs, mns, r, x);
            curr += update(mns, mxs, r, 1.0 / x);
            result += curr;
        }
        return result;
    }
};

// Time:  O(n^2)
// Space: O(1)
// brute force
class Solution2 {
public:
    double extremumRatioSum(vector<int>& nums) {
        double result = 0.0;
        for (int i = 0; i < size(nums); ++i) {
            double mx = nums[i], mn = nums[i];
            for (int j = i; j < size(nums); ++j) {
                mx = max(mx, static_cast<double>(nums[j]));
                mn = min(mn, static_cast<double>(nums[j]));
                result += mx / mn;
            }
        }
        return result;
    }
};
