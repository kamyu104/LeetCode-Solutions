# Time:  O(n + qlogn)
# Space: O(n)

# fenwick tree
class BIT(object):  # 0-indexed.
    def __init__(self, nums):
        self.__bit = [0]*(len(nums)+1)  # Extra one for dummy node.
        for i in xrange(1, len(self.__bit)):
            self.__bit[i] = nums[i-1] + self.__bit[i-1]
        for i in reversed(xrange(1, len(self.__bit))):
            last_i = i - (i & -i)
            self.__bit[i] -= self.__bit[last_i]

    def add(self, i, val):
        i += 1  # Extra one for dummy node.
        while i < len(self.__bit):
            self.__bit[i] += val
            i += (i & -i)

    def query(self, i):
        i += 1  # Extra one for dummy node.
        ret = 0
        while i > 0:
            ret += self.__bit[i]
            i -= (i & -i)
        return ret


class Solution(object):
    def rangeWeightedSum(self, nums, queries):
        """
        :type nums: List[int]
        :type queries: List[List[int]]
        :rtype: List[int]
        """
        bit1 = BIT(nums)
        bit2 = BIT([i*x for i, x in enumerate(nums)])
        result = []
        for q in queries:
            if q[0] != 1:
                l, r = q[1], q[2]
                result.append((bit2.query(r)-bit2.query(l-1))-(l-1)*(bit1.query(r)-bit1.query(l-1)))
                continue
            i, x = q[1], q[2]
            diff = x-nums[i]
            if not diff:
                continue
            nums[i] = x
            bit1.add(i, diff)
            bit2.add(i, i*diff)
        return result
