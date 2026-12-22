# Time:  O(n)
# Space: O(1)

# array
class Solution(object):
    def extremumRatioSum(self, nums):
        """
        :type nums: List[int]
        :rtype: int
        """
        result = l = 0
        for i in xrange(len(nums)):
            l += 1
            if not (i+1 == len(nums) or nums[i+1] != nums[i]):
                continue
            result += (l+1)*l//2
            l = 0
        return result
