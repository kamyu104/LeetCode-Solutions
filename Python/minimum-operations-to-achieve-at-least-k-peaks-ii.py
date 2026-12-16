# Time:  O(n * k^3)
# Space: O(n * k)

# dp
class Solution(object):
    def minOperations(self, nums, k):
        if 2*k > len(nums):
            return -1
        if sum(nums[i-1] < nums[i] > nums[(i+1)%len(nums)] for i in xrange(len(nums))) >= k:
            return 0
        dp = []
        for i in xrange(len(nums)):
            prev = curr = 0
            tmp = [curr]
            for j in xrange(k):
                x = (i+2*j+1)%len(nums)
                for y in ((x-1)%len(nums), (x+1)%len(nums)):
                    prev, curr = curr, curr+max(max((nums[y]+1)-nums[x], 0)-(curr-prev), 0)
                tmp.append(curr)
            dp.append(tmp)
        result = float("inf")
        for i in xrange(min(len(nums), 2*k+1)):
            dp2 = dp[i][:]
            for j in xrange(i+1, i+len(nums)-2*k):
                for x in reversed(xrange(1, k+1)):
                    for y in xrange(x):
                        dp2[x] = min(dp2[x], dp2[y]+dp[(j+2*y)%len(dp)][x-y])
            result = min(result, dp2[k])
        return result
