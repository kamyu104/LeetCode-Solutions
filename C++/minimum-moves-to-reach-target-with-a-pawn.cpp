// Time:  O(1)
// Space: O(1)

// case works
class Solution {
public:
    int minMoves(vector<int>& start, vector<int>& target) {
        const auto& dc = abs(start[1] - target[1]);
        if (dc == 0 and target[0] >= start[0]) {
            return target[0] - start[0] - (start[0] == 2 && target[0] >= 4);
        }
        const auto& dr = 8 - target[0];
        return (8 - start[0] - (start[0] == 2)) + (dr == 0 || dc == 0 || dr == dc || dr * dc == 2 ? 1 : 2);
    }
};
