# Time:  O(n + rlogr / 64)
# Space: O(n + r / 64)

# prefix sum, bitmasks, dp
class Solution(object):
    def minSetBits(self, nums, k):
        """
        :type nums: List[int]
        :type k: int
        :rtype: int
        """
        B = 6
        MASKS = [((1<<(1<<i))-1) * (((1<<(1<<B))-1)//((1<<(2*(1<<i)))-1)) for i in xrange(B)]
        prefix = [0]*len(nums)
        for i in xrange(len(nums)):
            prefix[i] = nums[i] if i-1 < 0 or i%k == 0 else nums[i]&prefix[i-1]
        suffix = [0]*len(nums)
        for i in reversed(xrange(len(nums))):
            suffix[i] = nums[i] if i+1 == len(nums) or (i+1)%k == 0 else nums[i]&suffix[i+1]
        xs = [suffix[i]&prefix[i+(k-1)] for i in xrange(len(nums)-(k-1))]
        if 0 in xs:
            return -1
        l = max(xs).bit_length()
        dp = [0]*max(1, (1<<l)>>B)
        for x in xs:
            dp[x>>B] |= 1<<(x&((1<<B)-1))
        for i in xrange(l):
            if i-B < 0:
                dp = [x|((x&MASKS[i])<<(1<<i)) for x in dp]
                continue
            for mask in xrange(len(dp)):
                if mask&(1<<(i-B)):
                    dp[mask] |= dp[mask^(1<<(i-B))]
        cnt = [0]*(1<<l)
        for mask in xrange(1, len(cnt)):
            cnt[mask] = cnt[mask>>1]+(mask&1)
        return min(cnt[y] for y in xrange(1, 1<<l) if not dp[(((1<<l)-1)^y)>>B]&(1<<((((1<<l)-1)^y)&((1<<B)-1))))


# Time:  O(n + rlogr)
# Space: O(n + r)
# prefix sum, bitmasks, dp
class Solution2(object):
    def minSetBits(self, nums, k):
        """
        :type nums: List[int]
        :type k: int
        :rtype: int
        """
        prefix = [0]*len(nums)
        for i in xrange(len(nums)):
            prefix[i] = nums[i] if i-1 < 0 or i%k == 0 else nums[i]&prefix[i-1]
        suffix = [0]*len(nums)
        for i in reversed(xrange(len(nums))):
            suffix[i] = nums[i] if i+1 == len(nums) or (i+1)%k == 0 else nums[i]&suffix[i+1]
        xs = [suffix[i]&prefix[i+(k-1)] for i in xrange(len(nums)-(k-1))]
        if 0 in xs:
            return -1
        l = max(xs).bit_length()
        dp = [False]*(1<<l)
        for x in xs:
            dp[x] = True
        for i in xrange(l):
            for mask in xrange(1<<l):
                if mask&(1<<i) and dp[mask^(1<<i)]:
                    dp[mask] = True
        cnt = [0]*(1<<l)
        for mask in xrange(1, len(cnt)):
            cnt[mask] = cnt[mask>>1]+(mask&1)
        return min(cnt[y] for y in xrange(1, 1<<l) if not dp[((1<<l)-1)^y])
