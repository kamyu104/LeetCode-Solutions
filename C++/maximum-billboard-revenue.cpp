// Time:  O(n)
// Space: O(n)

// prefix sum, two pointers
class Solution {
public:
    long long maxRevenue(vector<int>& positions, vector<int>& revenue, int gap, int boost) {
        vector<int64_t> prefix(size(revenue) + 1);
        for (int i = 0, j = -1; i < size(revenue); ++i) {
            for (; positions[j + 1] <= positions[i] - gap; ++j);
            prefix[i + 1] = max(prefix[i], revenue[i] + prefix[j + 1]);
        }
        vector<int64_t> suffix(size(revenue) + 1);
        for (int i = size(revenue) - 1, j = size(revenue); i >= 0; --i) {
            for (; positions[j - 1] >= positions[i] + gap; --j);
            suffix[i] = max(suffix[i + 1], revenue[i] + suffix[j]);
        }
        int64_t result = prefix.back();
        for (int i = 0, left = -1, right = 0; i < size(revenue); ++i) {
            for (; positions[left + 1] <= positions[i] - 2 * gap; ++left);
            for (; right < size(positions) && positions[right] < positions[i] + 2 * gap; ++right);
            result = max(result, prefix[left + 1] + static_cast<int64_t>(boost) * revenue[i] + suffix[right]);
        }
        return result;
    }
};
