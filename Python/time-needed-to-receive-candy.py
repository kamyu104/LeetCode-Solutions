# Time:  O(1)
# Space: O(1)

# math
class Solution(object):
    def candyDistribution(self, numAdults, numChildren):
        """
        :type numAdults: int
        :type numChildren: int
        :rtype: int
        """
        def ceil_divide(a, b):
            return (a+b-1)//b
        
        return 5*(min(ceil_divide(numChildren+1, 8), ceil_divide(numAdults+(numChildren+1), 12))-1)
