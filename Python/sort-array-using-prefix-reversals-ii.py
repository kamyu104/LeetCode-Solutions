# Time:  O(E * (n + logE)) = O(E * (n + logV)) = O(n! * m * (n + log(n!))) = O(n! * m * (n + nlogn)) = O(n! * m * nlogn), n = len(nums), m = len(pre) <= n, V = n!, E = V * m = n! * m
# Space: O((V + E) * n) = O(E * n) = O(n! * m * n)

import heapq


# dijkstra's algorithm
class Solution(object):
    def sortArray(self, nums, pre, cost):
        """
        :type nums: List[int]
        :type pre: List[int]
        :type cost: List[int]
        :rtype: int
        """
        start = tuple(nums)
        target = tuple(xrange(len(nums)))
        if start == target:
            return 0
        dist = {start:0}
        min_heap = [(dist[start], start)]
        while min_heap:
            d, a = heapq.heappop(min_heap)
            if d != dist[a]:
                continue
            if a == target:
                return d
            for i in xrange(len(pre)):
                if pre[i] == 1:
                    continue
                na, nd = a[:pre[i]][::-1]+a[pre[i]:], d+cost[i]
                if na in dist and nd >= dist[na]:
                    continue
                dist[na] = nd
                heapq.heappush(min_heap, (dist[na], na))
        return -1
