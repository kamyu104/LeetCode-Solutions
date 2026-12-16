# Time:  O(n^3 * r / 64)
# Space: O(n^2 * r / 64)

# dp, bitmasks
class Solution(object):
    def longestMirrorSubsequence(self, nums):
        """
        :type nums: List[int]
        :rtype: int
        """
        mn = min(nums)
        for i in xrange(len(nums)):
            nums[i] -= mn
        left, right = [1]*len(nums), [1]*len(nums)
        result = 1
        for l in xrange(1, len(nums)//2+1):
            remain = len(nums)-2*l
            for i in xrange(remain+1):
                left[i] = (left[i-1] if i-1 >= 0 else 0)|(left[i]<<nums[(l-1)+i])
                right[i] = (right[i-1] if i-1 >= 0 else 0)|(right[i]<<nums[-(l+i)])
            if any(left[i]&right[remain-i] for i in xrange(remain+1)):
                result = 2*l
            if any(left[i]&right[(remain-1)-i] for i in xrange(remain)):
                result = 2*l+1
        return result


# Time:  O(n^3 * r / 64)
# Space: O(n^3 * r / 64]
# prefix sum, dp, bitmasks
class Solution2(object):
    def longestMirrorSubsequence(self, nums):
        """
        :type nums: List[int]
        :rtype: int
        """
        mn = min(nums)
        for i in xrange(len(nums)):
            nums[i] -= mn
        total = sum(nums)
        right = [0]*(len(nums)+1)
        right[-1] = 1
        for i in reversed(xrange(len(nums))):
            right[i] = right[i+1]|(right[i+1]<<((total+1)+nums[i]))
        result = left = 1
        for i in xrange(len(nums)):
            even = ((left&right[i]).bit_length()-1)/(total+1)
            odd = ((left&right[i+1]).bit_length()-1)/(total+1)
            result = max(result, 2*even, 2*odd+1)
            left |= left<<((total+1)+nums[i])
        return result


# Time:  O(n^3 * r / 64)
# Space: O(n^3 * r / 64)
# prefix sum, dp, bitmasks
class Solution3(object):
    def longestMirrorSubsequence(self, nums):
        """
        :type nums: List[int]
        :rtype: int
        """
        mn = min(nums)
        for i in xrange(len(nums)):
            nums[i] -= mn
        total = sum(nums)
        right = [[0]*(total+1) for _ in xrange(len(nums)+1)]
        right[-1][0] = 1
        for i in reversed(xrange(len(nums))):
            right[i] = right[i+1][:]
            for j in reversed(xrange(nums[i], len(right[i]))):
                right[i][j] |= right[i][j-nums[i]]<<1
        left = [0]*(total+1)
        left[0] = 1
        result = 1
        for i in xrange(len(nums)):
            even = reduce(lambda accu, x: accu|x, (left[j]&right[i][j] for j in xrange(len(left))), 0).bit_length()-1
            odd = reduce(lambda accu, x: accu|x, (left[j]&right[i+1][j] for j in xrange(len(left))), 0).bit_length()-1
            result = max(result, 2*even, 2*odd+1)
            for j in reversed(xrange(nums[i], len(left))):
                left[j] |= left[j-nums[i]]<<1
        return result
