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
