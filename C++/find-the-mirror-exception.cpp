// Time:  O(nlogr)
// Space: O(1)

// array
class Solution {
public:
    int findMirrorException(vector<int>& nums) {
        const auto& reverse = [](int x) {
            int result = 0;
            for (; x; x /= 10) {
                result = result * 10 + x % 10;
            }
            return result;
        };

        unordered_set<int> lookup(cbegin(nums), cend(nums));
        for (const auto& x : nums) {
            if (!lookup.count(reverse(x))) {
                return x;
            }
        }
        return -1;
    }
};
