# Time:  O(n + 26)
# Space: O(26)

# freq table, greedy
class Solution(object):
    def findPermutationDifference(self, s, t):
        """
        :type s: str
        :type t: str
        :rtype: int
        """
        diff = [0]*26
        result = curr = 0
        for i in xrange(len(s)):
            curr += 1 if diff[ord(s[i])-ord('a')] >= 0 else -1
            diff[ord(s[i])-ord('a')] += 1
            curr += 1 if diff[ord(t[i])-ord('a')] <= 0 else -1
            diff[ord(t[i])-ord('a')] -= 1
            result += curr
        return result
