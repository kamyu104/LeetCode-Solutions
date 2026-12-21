# Time:  O(1)
# Space: O(1)

# case works
class Solution(object):
    def minMoves(self, start, target):
        """
        :type start: List[int]
        :type target: List[int]
        :rtype: int
        """
        dc = abs(start[1]-target[1])
        if dc == 0 and target[0] >= start[0]:
            return target[0]-start[0]-(start[0] == 2 and target[0] >= 4)
        dr = 8-target[0]
        return (8-start[0]-(start[0] == 2))+(1 if dr == 0 or dc == 0 or dr == dc or dr*dc == 2 else 2)
