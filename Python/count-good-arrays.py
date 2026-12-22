# Time:  O(n * r), r = max(nums)
# Space: O(r)

# dp
class Solution(object):
    def countGoodArrays(self, nums):
        """
        :type nums: List[int]
        :rtype: int
        """
        MOD = 10**9+7
        dp = [0]+[1]*nums[0]+[0]
        for i in xrange(1, len(nums)):
            x = nums[i]
            if not x+1 < len(dp):
                x = len(dp)-1
                dp.append(0)
            dp = [0]+[(dp[j-1]+dp[j]+dp[j+1])%MOD for j in xrange(1, x+1)]+[0]
        return reduce(lambda accu, x: (accu+x)%MOD, dp, 0)
