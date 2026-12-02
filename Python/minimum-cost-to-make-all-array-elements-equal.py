# Time:  O(n)
# Space: O(1)

# greedy
class Solution(object):
    def minCost(self, nums):
        """
        :type nums: List[int]
        :rtype: int
        """
        result = float("inf")
        l = 0
        for i in xrange(len(nums)):
            l += 1
            if i+1 == len(nums) or nums[i+1] != nums[i]:
                if l != 1 or 0 < i < len(nums)-1:
                    result = min(result, (len(nums)-l)*nums[i])
                l = 0
        return result
