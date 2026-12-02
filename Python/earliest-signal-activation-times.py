# Time:  O(n + mlogm)
# Space: O(n + m)

import heapq


# heap
class Solution(object):
    def earliestActivationTimes(self, n, edges, requiredSignals):
        """
        :type n: int
        :type edges: List[List[int]]
        :type requiredSignals: List[int]
        :rtype: List[int]
        """
        adj = [[] for _ in xrange(n)]
        for u, v, d in edges:
            adj[u].append((v, d))
        result = [-1]*n
        requiredSignals[0] = 1
        min_heap = [(0, 0)]
        while min_heap:
            t, u = heapq.heappop(min_heap)
            requiredSignals[u] -= 1
            if requiredSignals[u]:
                continue
            result[u] = t
            for v, d in adj[u]:
                heapq.heappush(min_heap, (t+d, v))
        return result
