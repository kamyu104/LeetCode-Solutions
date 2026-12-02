# Time:  O(n)
# Space: O(1)

# dp
class Solution(object):
    def minCost(self, nums):
        """
        :type nums: List[int]
        :rtype: int
        """
        dp = [0, float("inf")]
        for i in xrange(1, len(nums)-1):
            dp[0], dp[1] = min(dp[0], dp[1]+nums[i]), min(dp[1], dp[0]+nums[i])
        return dp[0]+(nums[0]+nums[-1])
