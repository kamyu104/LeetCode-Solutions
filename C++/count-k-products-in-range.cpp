// Time:  O(k * r^((k-2)/(k-1)) + r * (logr)^(k-2) / ((k-2)! * (k-1)!) + r) = O(r * (logr)^(k-2) / ((k-2)! * (k-1)!))
// Space: O(r)

// backtracking, pruning, combinatorics
class Solution {
public:
    int countKProducts(int k, int l, int r) {
        const auto& ceil_divide = [](int a, int b) {
            return (a + b - 1) / b;
        };

        int total = 1;
        for (int i = 2; i <= k; ++i) {
            total *= i;
            if (total > r) {
                return 0;
            }
        }
        l = max(l, total);
        vector<char> lookup(r - l + 1);
        const auto backtracking = [&](this auto&& backtracking, int total, int curr, int cnt) {
            if (cnt == 1) {
                for (int i = max(curr, ceil_divide(l, total)); total * i <= r; ++i) {
                    lookup[total * i - l] = 1;
                }
                return;
            }
            int mn = total;
            for (int i = 0; i < cnt; ++i) {
                mn *= (curr + i);
            }
            for (; mn <= r; ++curr) {
                backtracking(total * curr, curr + 1, cnt - 1);
                mn = (mn / curr) * (curr + cnt);
            }
        };

        backtracking(1, 2, k - 1);
        return ranges::count(lookup, 1);
    }
};
