# Time:  O(n)
# Space: O(n)

import collections


# dp, convex hull trick
class Solution(object):
    def maxScore(self, events, transitionCost, decay):
        """
        :type events: List[List[int]]
        :type transitionCost: List[List[int]]
        :type decay: List[int]
        :rtype: int
        """
        def check(l1, l2, l3):
            return (l1[1]-l2[1])*(l3[0]-l2[0]) < (l2[1]-l3[1])*(l2[0]-l1[0])

        def f(i, s):
            hull, x = hulls[s], decay[s]*i
            base[s] += events[i][s]-x
            line = (i, ((max(dp[p]-transitionCost[p][s] for p in xrange(len(dp)) if p != s) if i else 0)+events[i][s])-(base[s]+i*x))
            while len(hull) >= 2 and not check(hull[-2], hull[-1], line):
                hull.pop()
            hull.append(line)
            while len(hull) >= 2 and base[s]+(hull[0][0]*x+hull[0][1]) < base[s]+(hull[1][0]*x+hull[1][1]):
                hull.popleft()
            return base[s]+(hull[0][0]*x+hull[0][1])

        hulls = [collections.deque() for _ in xrange(len(decay))]
        base, dp = [0]*len(decay), [0]*len(decay)
        for i in xrange(len(events)):
            dp = [f(i, s) for s in xrange(len(decay))]
        return max(dp)


# Time:  O(n^2)
# Space: O(n)
# dp
class Solution2(object):
    def maxScore(self, events, transitionCost, decay):
        totals = [[] for _ in xrange(len(decay))]
        dp = [0]*len(decay)
        for i in xrange(len(events)):
            new_dp = []
            for s in xrange(len(decay)):
                for j in xrange(i):
                    totals[s][j] += events[i][s]-decay[s]*(i-j)
                totals[s].append(events[i][s]+(max(dp[p]-transitionCost[p][s] for p in xrange(len(dp)) if p != s) if i else 0))
                new_dp.append(max(totals[s]))
            dp = new_dp
        return max(dp)
