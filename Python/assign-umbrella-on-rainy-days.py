# Time:  O(n)
# Space: O(1)

# freq table
class Solution(object):
    def assignUmbrella(self, rain):
        """
        :type rain: List[int]
        :rtype: List[str]
        """
        result = ["None"]*len(rain)
        cnt = [0]*2
        for i in xrange(len(rain)):
            if i+1 < len(rain) and rain[i] == rain[i+1] == 1:
                if cnt[0] <= cnt[1]:
                    result[i] = "Alice"
                    cnt[0] += 1
                else:
                    result[i] = "Bob"
                    cnt[1] += 1
            elif rain[i]:
                result[i] = "Bob"
                cnt[1] += 1
        return result
