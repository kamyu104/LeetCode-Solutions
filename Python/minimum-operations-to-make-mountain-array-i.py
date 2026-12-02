# Time:  O(nlogn)
# Space: O(n)

import heapq


# dp, heap, slope trick
class Solution(object):
    def minOperations(self, nums):
        """
        :type nums: List[int]
        :rtype: int
        """
        def slope_trick(a):
            result = []
            cost = 0
            max_heap = []
            for i, x in enumerate(a):
                y = x-i
                if y-1 < 0:
                    cost -= y-1
                    y = 1
                heapq.heappush(max_heap, -y)
                heapq.heappush(max_heap, -y)
                mx = -heapq.heappop(max_heap)
                cost += mx-y
                result.append((cost, mx+i))
            return result

        if len(nums) < 3:
            return -1
        left = slope_trick(nums)
        right = slope_trick(reversed(nums))
        return min(left[i][0]+right[~i][0]-(min(left[i][1], right[~i][1])-nums[i]) for i in xrange(1, len(nums)-1))


# Time:  O(n * r)
# Space: O(n * r)
# dp
class Solution2(object):
    def minOperations(self, nums):
        """
        :type nums: List[int]
        :rtype: int
        """
        INF = float("inf")
        def f(a):
            dp, prev = [], [0]*(mx+1)
            for i, x in enumerate(a):
                curr, mn = [INF]*(mx+1), prev[0]
                for y in xrange(1, len(curr)):
                    curr[y] = mn+abs(y-x)
                    mn = min(mn, prev[y])
                dp.append(curr)
                prev = curr
            return dp

        if len(nums) < 3:
            return -1
        mx = max(nums)+(len(nums)-2)
        left = f(nums)
        right = f(reversed(nums))
        return min(left[i][x]+right[~i][x]-abs(nums[i]-x) for i in xrange(1, len(nums)-1) for x in xrange(1, len(left[i])))
