# Time:  O(k * r^((k-2)/(k-1)) + r * (logr)^(k-2) / ((k-2)! * (k-1)!) + r) = O(r * (logr)^(k-2) / ((k-2)! * (k-1)!))
# Space: O(r)

# backtracking, pruning, combinatorics
class Solution(object):
    def countKProducts(self, k, l, r):
        def ceil_divide(a, b):
            return (a+b-1)//b

        def backtracking(total, curr, cnt):
            if cnt == 1:
                i = total*max(curr, ceil_divide(l, total))
                lookup[i-l::total] = b'\x01'*((r-i)//total+1)
                return
            mn = total
            for i in xrange(cnt):
                mn *= curr+i
            while mn <= r:  # pruning
                backtracking(total*curr, curr+1, cnt-1)
                mn = (mn//curr)*(curr+cnt)
                curr += 1

        total = reduce(lambda accu, x: accu*x, xrange(1, k+1), 1)
        if total > r:
            return 0
        l = max(l, total)
        lookup = bytearray(r-l+1)
        backtracking(1, 2, k-1)
        return lookup.count(b'\x01')
