// Time:  O(n + 26)
// Space: O(26)

// freq table, greedy
class Solution {
public:
    long long findPermutationDifference(string s, string t) {
        vector<int> diff(26);
        int64_t result = 0;
        for (int i = 0, curr = 0; i < size(s); ++i) {
            curr += diff[s[i] - 'a'] >= 0 ? 1 : -1;
            ++diff[s[i] - 'a'];
            curr += diff[t[i] - 'a'] <= 0 ? 1 : -1;
            --diff[t[i] - 'a'];
            result += curr;
        }
        return result;
    }
};
