# Time:  O(n + 26^2 + q)
# Space: O(26^2)

# hash table, doubly linked list, precompute
class Solution(object):
    def balancedSplits(self, s, queries):
        """
        :type s: str
        :type queries: List[str]
        :rtype: List[int]
        """
        first, last = [-1]*26, [-1]*26
        for i, x in enumerate(s):
            if first[ord(x)-ord('a')] == -1:
                first[ord(x)-ord('a')] = i
            last[ord(x)-ord('a')] = i
        events = []
        for i, x in enumerate(s):
            if first[ord(x)-ord('a')] == i:
                events.append((i, ord(x)-ord('a')))
            if last[ord(x)-ord('a')] == i:
                events.append((i, ord(x)-ord('a')))
        node = [[] for _ in xrange(26)] 
        for j, (_, x) in enumerate(events):
            node[x].append(j)
        lookup = [[0]*26 for _ in xrange(26)] 
        for c in xrange(26):
            arr = [len(events)]+[i for i in xrange(len(events)) if events[i][1] >= c]
            nxt, prv = [-1]*(len(events)+1), [-1]*(len(events)+1)
            for i in xrange(len(arr)):
                nxt[arr[i]], prv[arr[(i+1)%len(arr)]] = arr[(i+1)%len(arr)], arr[i]
            t = (len(arr)-1)//2
            ptr = arr[t]
            for d in reversed(xrange(c, 26)):
                if t:
                    lookup[c][d] = -1 if events[nxt[ptr]][0] == events[ptr][0] else events[ptr][0]
                if first[d] == -1:
                    continue
                u, v = node[d]
                k = (u <= ptr)+(v <= ptr)
                ptr = nxt[ptr] if k == 2 else prv[ptr] if k == 0 or ptr == u else ptr
                for w in (u, v):
                    nxt[prv[w]], prv[nxt[w]] = nxt[w], prv[w]
                    nxt[w] = prv[w] = -1
                t -= 1
        return [lookup[ord(q[0])-ord('a')][ord(q[1])-ord('a')] for q in queries] 
