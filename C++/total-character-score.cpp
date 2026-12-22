// Time:  O(n + 26)
// Space: O(26)

// freq table
class Solution {
public:
    int calculateScore(string word, string chars, vector<int>& limits) {
        vector<int> cnt(26);
        for (const auto& x : word) {
            ++cnt[x - 'a'];
        }
        int result = 0;
        for (int i = 0; i < size(chars); ++i) {
            result += min(cnt[chars[i] - 'a'], limits[i]);
        }
        return result;
    }
};
