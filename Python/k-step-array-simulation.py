# Time:  O(n)
# Space: O(1)

# simulation, invariant
class Solution(object):
    def simulateArray(self, nums, k):
        """
        :type nums: List[int]
        :type k: int
        :rtype: List[int]
        """
        POS_INF = float("inf")
        NEG_INF = float("-inf")
        def get(i):
            return nums[i] if 0 <= i < len(nums) else NEG_INF

        prev2 = prev = POS_INF
        for i, x in enumerate(nums):
            if prev < x > get(i+1):
                nums[i] += k
            elif prev >= x <= get(i+1):
                nums[i] -= k
            elif prev < x == get(i+1) <= get(i+2) or prev2 >= prev == x > get(i+1):
                nums[i] += k-1
            prev2, prev = prev, x
        return nums
