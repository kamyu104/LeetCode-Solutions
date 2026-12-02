# Time:  O(n)
# Space: O(n)

# prefix sum, two pointers
class Solution(object):
    def maxRevenue(self, positions, revenue, gap, boost):
        """
        :type positions: List[int]
        :type revenue: List[int]
        :type gap: int
        :type boost: int
        :rtype: int
        """
        prefix = [0]*(len(revenue)+1)
        j = -1
        for i in xrange(len(revenue)):
            while positions[j+1] <= positions[i]-gap:
                j += 1
            prefix[i+1] = max(prefix[i], revenue[i]+prefix[j+1])
        suffix = [0]*(len(revenue)+1)
        j = len(revenue)
        for i in reversed(xrange(len(revenue))):
            while positions[j-1] >= positions[i]+gap:
                j -= 1
            suffix[i] = max(suffix[i+1], revenue[i]+suffix[j])
        result = prefix[-1]
        left, right = -1, 0
        for i in xrange(len(revenue)):
            while positions[left+1] <= positions[i]-2*gap:
                left += 1
            while right < len(positions) and positions[right] < positions[i]+2*gap:
                right += 1
            result = max(result, prefix[left+1]+boost*revenue[i]+suffix[right])
        return result
