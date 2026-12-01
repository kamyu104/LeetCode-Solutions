# Time:  O(n)
# Space: o(1)

# array
class Solution(object):
    def countDominantElements(self, nums):
        """
        :type nums: List[int]
        :rtype: int
        """
        return sum((nums[i]-nums[i-1] if i-1 >= 0 else 0)+(nums[i]-nums[i+1] if i+1 < len(nums) else 0) >= 0 for i in xrange(len(nums)))
