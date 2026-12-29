# Time:  O(nlogr), r = max(r)
# Space: O(logr)

# dp
def gcd(a, b):
    while b:
        a, b = b, a%b
    return a


class Solution(object):
    def countSubarrays(self, nums):
        """
        :type nums: List[int]
        :rtype: int
        """
        result = 0
        dp = []
        for x in nums:
            new_dp = [[x, x, 1]]
            for a, g, c in dp:
                na, ng = a&x, gcd(g, x)
                if na == new_dp[-1][0] and ng == new_dp[-1][1]:
                    new_dp[-1][2] += c
                else:
                    if new_dp[-1][0] == new_dp[-1][1]:
                        result += new_dp[-1][2]
                    new_dp.append([na, ng, c])
                if na == 0 and ng == 1:
                    break
            if new_dp[-1][0] == new_dp[-1][1]:
                result += new_dp[-1][2]
            dp = new_dp
        return result
