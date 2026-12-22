# Time:  O(n)
# Space: O(n)

# hash table
class Solution(object):
    def countSubarrays(self, nums):
        """
        :type nums: List[int]
        :rtype: int
        """
        return len(nums)-len(set(nums))
