# Time:  precompute: O(MAX_NUM)
#        runtime:    O(log(MAX_NUM) + n * min(d, r / logr))
# Space: O(MAX_NUM)

import collections
import bisect


# number theory, binary search, dp
def linear_sieve_of_eratosthenes(n):  # Time: O(n), Space: O(n)
    primes = []
    spf = [-1]*(n+1)  # the smallest prime factor
    for i in xrange(2, n+1):
        if spf[i] == -1:
            spf[i] = i
            primes.append(i)
        for p in primes:
            if i*p > n or p > spf[i]:
                break
            spf[i*p] = p
    return primes, spf


MAX_NUM = 10**7
PRIMES, SPF = linear_sieve_of_eratosthenes(MAX_NUM)
class Solution(object):
    def longestGoodSubsequence(self, nums):
        """
        :type nums: List[int]
        :rtype: int
        """
        i = bisect_right(PRIMES, max(nums)-min(nums))
        dp = {}
        for x in nums:
            cnt = 0
            if len(dp) < 2*i:
                for v, c in dp.iteritems():
                    if SPF[abs(x-v)] != abs(x-v):
                        continue
                    cnt = max(cnt, c)
            else:
                for j in xrange(i):
                    for s in (1, -1):
                        cnt = max(cnt, dp.get(x+s*PRIMES[j], 0))
            dp[x] = max(dp.get(x, 0), cnt+1)
        return max(dp.itervalues())
