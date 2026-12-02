# Time:  O(nlogr)
# Space: O(1)

# array
class Solution(object):
    def findMirrorException(self, nums):
        """
        :type nums: List[int]
        :rtype: int
        """
        def reverse(x):
            result = 0
            while x:
                result = result*10+x%10
                x //= 10
            return result

        lookup = set(nums)
        return next((x for x in nums if reverse(x) not in lookup), -1)
