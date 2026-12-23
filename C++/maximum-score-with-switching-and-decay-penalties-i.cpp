// Time:  O(n)
// Space: O(n)

// dp, convex hull trick
class Solution {
public:
    long long maxScore(vector<vector<int>>& events, vector<vector<int>>& transitionCost, vector<int>& decay) {
        using Line = pair<int64_t, int64_t>;

        const auto& check = [](const Line& l1, const Line& l2, const Line& l3) {
            return (l1.second - l2.second) * (l3.first - l2.first) < (l2.second - l3.second) * (l2.first - l1.first);
        };

        vector<deque<Line>> hulls(size(decay));
        vector<int64_t> base(size(decay)), dp(size(decay));
        const auto& f = [&](int i, int s) {
            auto& hull = hulls[s];
            const auto& x = static_cast<int64_t>(decay[s]) * i;
            base[s] += events[i][s] - x;
            int64_t mx = 0;
            if (i) {
                mx = numeric_limits<int64_t>::min();
                for (int p = 0; p < size(dp); ++p) {
                    if (p != s) {
                        mx = max(mx, dp[p] - transitionCost[p][s]);
                    }
                }
            }
            const Line line(i, (mx + events[i][s]) - (base[s] + i * x));
            while (size(hull) >= 2 && !check(hull[size(hull) - 2], hull[size(hull) - 1], line)) {
                hull.pop_back();
            }
            hull.emplace_back(line);
            while (size(hull) >= 2 && base[s] + (hull[0].first * x + hull[0].second) < base[s] + (hull[1].first * x + hull[1].second)) {
                hull.pop_front();
            }
            return base[s] + (hull[0].first * x + hull[0].second);
        };

        for (int i = 0; i < size(events); ++i) {
            dp = {f(i, 0), f(i, 1), f(i, 2)};
        }
        return ranges::max(dp);
    }
};

// Time:  O(n^2)
// Space: O(n)
// dp
class Solution2 {
public:
    long long maxScore(vector<vector<int>>& events, vector<vector<int>>& transitionCost, vector<int>& decay) {
        vector<vector<int64_t>> totals(size(decay));
        vector<int64_t> dp(size(decay));
        for (int i = 0; i < static_cast<int>(size(events)); ++i) {
            vector<int64_t> new_dp(size(decay));
            for (int s = 0; s < size(decay); ++s) {
                int64_t mx = 0;
                if (i) {
                    mx = numeric_limits<int64_t>::min();
                    for (int p = 0; p < size(dp); ++p) {
                        if (p != s) {
                            mx = max(mx, dp[p] - transitionCost[p][s]);
                        }
                    }
                }
                for (int j = 0; j < i; ++j) {
                    totals[s][j] += events[i][s] - static_cast<int64_t>(decay[s]) * (i - j);
                }
                totals[s].emplace_back(events[i][s] + mx);
                new_dp[s] = ranges::max(totals[s]);
            }
            dp = move(new_dp);
        }
        return ranges::max(dp);
    }
};
