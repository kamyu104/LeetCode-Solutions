# Time:  O((nlogr + q) * logn)
# Space: O(n + q)

# difference array, fenwick tree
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


def gcd(a, b):
    while b:
        a, b = b, a%b
    return a


class Solution(object):
    def countSubarrays(self, nums, queries):
        """
        :type nums: List[int]
        :type queries: List[List[int]]
        :rtype: List[int]
        """
        groups = [[] for _ in xrange(len(nums))]
        for i, (l, r) in enumerate(queries):
            groups[r].append((l, i))
        bit1, bit2 = BIT([1]*len(nums)), BIT(range(len(nums)))
        ands, gcds = nums[:], nums[:]
        result = [0]*len(queries)
        for r, x in enumerate(nums):
            for j in reversed(xrange(r)):
                a, g = ands[j]&x, gcd(gcds[j], x)
                if a == ands[j] and g == gcds[j]:
                    break
                d = (a == g)-(ands[j] == gcds[j])
                if d:
                    bit1.add(j, d)
                    bit2.add(j, d*r)
                ands[j], gcds[j] = a, g
            for l, i in groups[r]:
                result[i] = ((r+1)*(bit1.query(r)-bit1.query(l-1))-(bit2.query(r)-bit2.query(l-1)))
        return result
