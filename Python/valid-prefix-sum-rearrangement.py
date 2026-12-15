# Time:  O(n)
# Space: O(1)

# constructive algorithms
class Solution(object):
    def rearrangeArray(self, nums, k):
        """
        :type nums: List[int]
        :type k: int
        :rtype: List[int]
        """
        i = nums.index(min(nums))
        nums[0], nums[i] = nums[i], nums[0]
        i = nums.index(max(nums))
        nums[-1], nums[i] = nums[i], nums[-1]
        for i in xrange(len(nums)):
            k -= nums[i]
            if k:
                continue
            if i == len(nums)-1 or nums[0] == nums[-1]:
                return []
            if nums[i] == nums[-1]:
                nums[0], nums[-1] = nums[-1], nums[0]
            else:
                nums[i], nums[-1] = nums[-1], nums[i]                
            break
        return nums
