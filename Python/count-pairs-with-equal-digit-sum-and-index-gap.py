# Time:  O(n)
# Space: O(9 * logr) = O(1)

# freq table
class Solution(object):
    def countPairs(self, nums, d):
        """
        :type nums: List[int]
        :type d: int
        :rtype: int
        """
        def f(x):
            result = 0
            while x:
                x, r = divmod(x, 10)
                result += r
            return result

        
        for i in xrange(len(nums)):
            nums[i] = f(nums[i])
        result = 0
        cnt = [0]*(max(nums)+1)
        for i in xrange(d, len(nums)):
            cnt[nums[i-d]] += 1
            result += cnt[nums[i]]
        return result
