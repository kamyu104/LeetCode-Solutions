// Time:  O(1)
// Space: O(1)

// math
class Solution {
public:
    int maxLevel(int x, int fastRate, int slowRate, int t) {
        if (x < 70) {
            const auto& cnt = min(t / fastRate, 70 - x);
            x += cnt;
            t -= cnt * fastRate;
        }
        if (x >= 70) {
            const auto& cnt = min(t / slowRate, 100 - x);
            x += cnt;
            t -= cnt * slowRate;
        }
        return x;
    }
};
