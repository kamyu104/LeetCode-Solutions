// Time:  O(n)
// Space: O(1)

// freq table
class Solution {
public:
    vector<string> assignUmbrella(vector<int>& rain) {
        vector<string> result(size(rain), "None");
        vector<int> cnt(2);
        for (int i = 0; i < size(rain); ++i) {
            if (i + 1 < size(rain) && rain[i] == rain[i + 1] && rain[i + 1] == 1) {
                if (cnt[0] <= cnt[1]) {
                    result[i] = "Alice";
                    ++cnt[0];
                } else {
                    result[i] = "Bob";
                    ++cnt[1];
                }
            } else if (rain[i]) {
                result[i] = "Bob";
                ++cnt[1];
            }
        }
        return result;
    }
};
