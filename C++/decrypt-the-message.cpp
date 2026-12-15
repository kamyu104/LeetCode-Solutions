// Time:  O(n)
// Space: O(1)

// string
class Solution {
public:
    string decryptMessage(string s) {
        string result;
        for (int i = 0, l = 0, d = 0; i < size(s); ++i) {
            if (s[i] == '#') {
                continue;
            }
            if (!isdigit(s[i])) {
                result.push_back(s[i]);
                ++l;
                continue;
            }
            d = d * 10 + (s[i] - '0');
            if (i + 1 != size(s) && s[i + 1] != ' ') {
                continue;
            }
            for (int j = size(result) - l; j < size(result); ++j) {
                result[j] = (((result[j] - 'a') - d) % 26 + 26) % 26 + 'a';
            }
            l = -1, d = 0;
        }
        return result;
    }
};
