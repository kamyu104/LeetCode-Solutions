// Time:  O(1)
// Space: O(1)

// math
class Solution {
public:
    int minRange(int a, int b, int c) {
        const auto& mx = max({a, b, c});
        const auto& mn = min({a, b, c});
        return min(a + b + c - mx, mx) - mn;
    }
};
