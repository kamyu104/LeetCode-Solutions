// Time:  O(m * n)
// Space: O(m * n)

// bfs
class Solution {
public:
    int minStepsToTarget(vector<vector<int>>& grid, vector<int>& target) {
        static const int UP = 1 << 0, RIGHT = 1 << 1, DOWN = 1 << 2, LEFT = 1 << 3, VISITED = 1 << 4;
        static const vector<tuple<int, int, int>> DIRECTIONS = {{-1, 0, UP}, {0, 1, RIGHT}, {1, 0, DOWN}, {0, -1, LEFT}};

        grid[target[0]][target[1]] |= VISITED;
        vector<pair<int, int>> q = {pair(target[0], target[1])};
        int result = 0;
        while (!empty(q)) {
            ++result;
            vector<pair<int, int>> new_q;
            for (const auto& [r, c] : q) {
                for (const auto& [dr, dc, bit] : DIRECTIONS) {
                    if (!(grid[r][c] & bit)) {
                        continue;
                    }
                    const auto& nr = r + dr, &nc = c + dc;
                    if (!(0 <= nr && nr < size(grid) && 0 <= nc && nc < size(grid[0]))) {
                        return result;
                    }
                    if (grid[nr][nc] & VISITED) {
                        continue;
                    }
                    grid[nr][nc] |= VISITED;
                    new_q.emplace_back(nr, nc);
                }
            }
            q = move(new_q);
        }
        return -1;
    }
};
