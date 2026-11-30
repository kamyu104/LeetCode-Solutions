# Time:  O(1)
# Space: O(1)

# math
class Solution(object):
    def minRange(self, a, b, c):
        """
        :type a: int
        :type b: int
        :type c: int
        :rtype: int
        """
        mx = max(a, b, c)
        mn = min(a, b, c)
        return min(a+b+c-mx, mx)-mn
