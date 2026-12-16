# Time:  O(m * n)
# Space: O(m * n)

# bfs
class Solution(object):
    def minStepsToTarget(self, grid, target):
        """
        :type grid: List[List[int]]
        :type target: List[int]
        :rtype: int
        """
        UP, RIGHT, DOWN, LEFT, VISITED = [1<<i for i in xrange(5)]
        DIRECTIONS = [(-1, 0, UP), (0, 1, RIGHT), (1, 0, DOWN), (0, -1, LEFT)]
        grid[target[0]][target[1]] |= VISITED
        q = [target]
        result = 0
        while q:
            result += 1
            new_q = []
            for r, c in q:
                for dr, dc, bit in DIRECTIONS:
                    if not grid[r][c]&bit:
                        continue
                    nr, nc =r+dr, c+dc
                    if not (0 <= nr < len(grid) and 0 <= nc < len(grid[0])):
                        return result
                    if grid[nr][nc]&VISITED:
                        continue
                    grid[nr][nc] |= VISITED
                    new_q.append((nr, nc))
            q = new_q
        return -1
