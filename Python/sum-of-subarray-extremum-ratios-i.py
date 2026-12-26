# Time:  O(nlogn)
# Space: O(n)

import bisect


# prefix sum, binary search, stack
class Solution(object):
    def extremumRatioSum(self, nums):
        """
        :type nums: List[int]
        :rtype: float
        """
        INF = float("inf")
        def prefix(stk, i):
            if not i:
                return 0
            idx, x, total = stk[bisect.bisect_left(stk, (i,))]
            return total-(idx-i)*x

        def update(stk1, stk2, r, x):
            diff = 0.0
            while stk1[-1][1] <= x:
                right, prev, _ = stk1.pop()
                diff += (x-prev)*(prefix(stk2, right)-prefix(stk2, stk1[-1][0]))
            left, _, total = stk1[-1]
            stk1.append((r+1, x, total+((r+1)-left)*x))
            return diff

        mxs = [(0, INF, 0)]
        mns = [(0, INF, 0)]
        result = curr = 0
        for r, x in enumerate(nums):
            curr += 1
            curr += update(mxs, mns, r, x)
            curr += update(mns, mxs, r, 1.0/x)
            result += curr
        return result


# Time:  O(n^2)
# Space: O(1)
# brute force
class Solution2(object):
    def extremumRatioSum(self, nums):
        """
        :type nums: List[int]
        :rtype: float
        """
        result = 0.0
        for i in xrange(len(nums)):
            mx = mn = nums[i]
            for j in xrange(i, len(nums)):
                mx = max(mx, nums[j])
                mn = min(mn, nums[j])
                result += (1.0*mx)/mn
        return result
