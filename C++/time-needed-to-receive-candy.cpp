// Time:  O(1)
// Space: O(1)

// math
class Solution {
public:
    int candyDistribution(int numAdults, int numChildren) {
        const auto& ceil_divide = [](int a, int b) {
            return (a + b - 1) / b;
        };

        return 5 * (min(ceil_divide(numChildren + 1, 8), ceil_divide(numAdults + (numChildren + 1), 12)) - 1);
    }
};
