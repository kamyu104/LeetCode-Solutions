# Time:  O(1)
# Space: O(1)

# math
class Solution(object):
    def maxLevel(self, x, fastRate, slowRate, t):
        """
        :type x: int
        :type fastRate: int
        :type slowRate: int
        :type t: int
        :rtype: int
        """
        if x < 70:
            cnt = min(t//fastRate, 70-x)
            x += cnt
            t -= cnt*fastRate
        if x >= 70:
            cnt = min(t//slowRate, 100-x)
            x += cnt
            t -= cnt*slowRate
        return x
