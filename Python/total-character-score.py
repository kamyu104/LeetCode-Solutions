# Time:  O(n + 26)
# Space: O(26)

# freq table
class Solution(object):
    def calculateScore(self, word, chars, limits):
        """
        :type word: str
        :type chars: str
        :type limits: List[int]
        :rtype: int
        """
        cnt = [0]*26
        for x in word:
            cnt[ord(x)-ord('a')] += 1
        return sum(min(cnt[ord(chars[i])-ord('a')], limits[i]) for i in xrange(len(chars)))
