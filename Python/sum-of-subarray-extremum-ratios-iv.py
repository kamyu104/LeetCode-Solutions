# Time:  O(rlogn), r = max(nums)
# Space: O(r)

# math, mono stack, union find, array-based linked list
class UnionFind(object):  # Time: O(n * alpha(n)), Space: O(n)
    def __init__(self, n):
        self.set = range(n)
        self.rank = [0]*n
        self.left = range(n)  # added
        self.right = range(n)  # added

    def find_set(self, x):
        stk = []
        while self.set[x] != x:  # path compression
            stk.append(x)
            x = self.set[x]
        while stk:
            self.set[stk.pop()] = x
        return x

    def union_set(self, x, y):
        x, y = self.find_set(x), self.find_set(y)
        if x == y:
            return False
        if self.rank[x] > self.rank[y]:  # union by rank
            x, y = y, x
        self.set[x] = self.set[y]
        if self.rank[x] == self.rank[y]:
            self.rank[y] += 1
        self.left[y] = min(self.left[x], self.left[y])  # added
        self.right[y] = max(self.right[x], self.right[y])  # added
        return True

    def left_set(self, x):  # added
        return self.left[self.find_set(x)]

    def right_set(self, x):  # added
        return self.right[self.find_set(x)]


class Solution(object):
    def extremumRatioSum(self, nums):
        def insert(t, i):
            if t >= len(head):
                return
            nxt[i] = head[t]
            head[t] = i
    
        left, right = [-1]*len(nums), [len(nums)]*len(nums)
        stk = []
        for i, x in enumerate(nums):
            while stk and nums[stk[-1]] > x:
                right[stk.pop()] = i
            if stk:
                left[i] = stk[-1]
            stk.append(i)
        head = [-1]*(max(nums)+1)
        nxt = [-1]*len(nums)
        lookup = [-1]*len(head)
        for i, x in enumerate(nums):
            lookup[x] = i
            insert(2*x, i)
        uf = UnionFind(len(nums))
        result = (len(nums)+1)*len(nums)//2
        for t in xrange(2, len(head)):
            i = head[t]
            while i != -1:
                ni = nxt[i]
                result += (i-left[i])*(right[i]-i)-(i-max(uf.left_set(i)-1, left[i]))*(min(uf.right_set(i)+1, right[i])-i)
                insert(t+nums[i], i)
                i = ni
            i = lookup[t]
            if i == -1:
                continue
            if i-1 >= 0 and nums[i-1] < t:
                uf.union_set(i, i-1)
            if i+1 < len(nums) and nums[i+1] < t:
                uf.union_set(i, i+1)
        return result


# Time:  O(rlogn), r = max(nums)
# Space: O(r)
# math, mono stack, union find
class Solution2(object):
    def extremumRatioSum(self, nums):
        left, right = [-1]*len(nums), [len(nums)]*len(nums)
        stk = []
        for i, x in enumerate(nums):
            while stk and nums[stk[-1]] > x:
                right[stk.pop()] = i
            if stk:
                left[i] = stk[-1]
            stk.append(i)
        buckets = [[] for _ in xrange(max(nums)+1)]
        lookup = [-1]*len(buckets)
        for i, x in enumerate(nums):
            lookup[x] = i
            if 2*x < len(buckets):
                buckets[2*x].append(i)
        uf = UnionFind(len(nums))
        result = (len(nums)+1)*len(nums)//2
        for t in xrange(2, len(buckets)):
            for i in buckets[t]:
                result += (i-left[i])*(right[i]-i)-(i-max(uf.left_set(i)-1, left[i]))*(min(uf.right_set(i)+1, right[i])-i)
                if t+nums[i] < len(buckets):
                    buckets[t+nums[i]].append(i)
            buckets[t] = []
            i = lookup[t]
            if i == -1:
                continue
            if i-1 >= 0 and nums[i-1] < t:
                uf.union_set(i, i-1)
            if i+1 < len(nums) and nums[i+1] < t:
                uf.union_set(i, i+1)
        return result
